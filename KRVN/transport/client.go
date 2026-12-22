package transport

import (
	"context"
	"crypto/tls"
	"crypto/x509"
	"krvn/udp"
	"net"
	"os"
	"strconv"
	"sync"
	"time"
	"unicode/utf8"
)

type Config struct {
	Directory                                    *Listing
	Short, Reclaim, Successor                    string
	Broker, CA, App, Pin, Password, Invite, Mode string
	Limit, UDPPort                               int
	RelayOnly                                    bool
}
type Event struct {
	Peer uint32
	Conn net.Conn
	Path string
	Err  error
	RTT  time.Duration
}
type Client struct {
	Successor             string
	Invite                string
	ID                    uint32
	Events                chan Event
	ctx                   context.Context
	stop                  context.CancelFunc
	tc                    *tls.Config
	broker, udpAddr, mode string
	private               bool
	conn                  net.Conn
	out                   chan frame
	done                  chan struct{}
	wg                    sync.WaitGroup
	mu                    sync.Mutex
	peers                 map[uint32]*slot
}
type slot struct {
	ctx   context.Context
	stop  context.CancelFunc
	conn  net.Conn
	path  string
	rtt   time.Duration
	ready bool
}

func (c *Client) Close() error { c.stop(); <-c.done; return nil }
func (c *Client) dial(ctx context.Context) (net.Conn, error) {
	d := tls.Dialer{Config: c.tc}
	return d.DialContext(ctx, "tcp", c.broker)
}
func Open(ctx context.Context, f Config) (*Client, error) {
	var invite Invitation
	if f.Mode == "" {
		f.Mode = "auto"
	}
	if f.Limit == 0 {
		f.Limit = 32
	}
	if f.Invite != "" {
		v, e := Parse(f.Invite)
		if e != nil || v.App != f.App || f.Broker != "" && v.Broker != f.Broker || f.Pin != "" && f.Pin != v.Pin {
			return nil, ErrInvite
		}
		invite = v
		f.Broker = v.Broker
		f.Pin = v.Pin
		f.UDPPort = v.UDPPort
		f.RelayOnly = f.RelayOnly || v.RelayOnly
	}
	port := endpoint(f.Broker)
	if f.UDPPort == 0 {
		f.UDPPort = port
	}
	if port == 0 || !modeOK(f.Mode) || f.Mode == "direct" && f.RelayOnly || !id(f.App, 64) || (f.Short == "" || f.Pin != "") && !id(f.Pin, 128) || f.Limit < 2 || f.Limit > 32 || f.UDPPort < 1 || f.UDPPort > 65535 || len(f.Password) > 128 || !utf8.ValidString(f.Password) {
		return nil, ErrProtocol
	}
	c, e := configured(f)
	if e != nil {
		return nil, e
	}
	dur, finish := context.WithTimeout(ctx, 8*time.Second)
	defer finish()
	t, e := c.dial(dur)
	if e != nil {
		return nil, e
	}
	success := false
	defer func() {
		if !success {
			t.Close()
		}
	}()
	abort := context.AfterFunc(ctx, func() { t.Close() })
	defer abort()
	deadline, _ := dur.Deadline()
	t.SetDeadline(deadline)
	typ := "create"
	if f.Invite != "" {
		typ = "join"
	}
	if f.Short != "" {
		if !validAlias(f.Short) || f.Invite != "" {
			return nil, ErrInvite
		}
		typ = "short"
		invite.Code = f.Short
	}
	if typ == "create" && f.Directory != nil {
		invite.Code = f.Reclaim
	}
	if e = writeFrame(t, frame{Directory: f.Directory, Successor: f.Successor, Type: typ, App: f.App, Mode: f.Mode, Policy: f.RelayOnly, Code: invite.Code, Token: invite.Token, Password: f.Password, Limit: f.Limit}); e != nil {
		return nil, e
	}
	res, e := readFrame(t)
	if e != nil {
		return nil, e
	}
	switch res.Type {
	case "full":
		return nil, ErrFull
	case "busy":
		return nil, ErrBusy
	case "path":
		return nil, ErrPath
	case "denied":
		return nil, ErrDenied
	case "ready":
	default:
		return nil, ErrProtocol
	}
	if res.Peer == 0 || (res.Peer == 1) != (typ == "create") || !validToken(res.Token) || !validAlias(res.Code) {
		return nil, ErrProtocol
	}
	c.ID = res.Peer
	c.Successor = res.Successor
	c.conn = t
	t.SetDeadline(time.Time{})
	if c.ID == 1 {
		v := Invitation{f.Broker, f.UDPPort, f.App, f.Pin, res.Code, res.Token, res.Expiry, f.RelayOnly}
		c.Invite = v.FormatInvite()
		if _, e = Parse(c.Invite); e != nil {
			return nil, e
		}
	} else if typ == "short" {
		if invite.Code != res.Code || (f.Pin != "" && res.Session != f.Pin) {
			return nil, ErrDenied
		}
		c.private = c.private || res.Policy
		c.Invite = Invitation{f.Broker, f.UDPPort, f.App, res.Session, res.Code, res.Token, res.Expiry, c.private}.FormatInvite()
		if _, e = Parse(c.Invite); e != nil {
			return nil, e
		}
	} else if invite.Code != res.Code || invite.Token != res.Token {
		return nil, ErrProtocol
	}
	c.ctx, c.stop = context.WithCancel(ctx)
	success = true
	go c.run()
	return c, nil
}
func (c *Client) Update(game int, spectators bool) bool {
	if c.ID != 1 || c.Successor == "" || game < 0 || game > 9999 || c.ctx.Err() != nil {
		return false
	}
	select {
	case c.out <- frame{Type: "update", Limit: game, Policy: spectators}:
		return true
	default:
		return false
	}
}
func (c *Client) send(f frame) {
	select {
	case c.out <- f:
	default:
		c.stop()
	}
}
func (c *Client) emit(e Event) {
	select {
	case c.Events <- e:
	default:
		c.stop()
	}
}
func (c *Client) run() {
	defer close(c.done)
	defer close(c.Events)
	abort := context.AfterFunc(c.ctx, func() { c.conn.(*tls.Conn).NetConn().Close() })
	defer abort()
	c.wg.Add(1)
	go func() {
		defer c.wg.Done()
		tick := time.NewTicker(15 * time.Second)
		defer tick.Stop()
		for {
			var f frame
			select {
			case <-c.ctx.Done():
				return
			case <-tick.C:
				f.Type = "ping"
			case f = <-c.out:
			}
			c.conn.SetWriteDeadline(time.Now().Add(5 * time.Second))
			if writeFrame(c.conn, f) != nil {
				c.stop()
				return
			}
		}
	}()
	for {
		c.conn.SetReadDeadline(time.Now().Add(45 * time.Second))
		f, e := readFrame(c.conn)
		if e != nil {
			if c.ctx.Err() == nil {
				c.emit(Event{Err: ErrClosed})
			}
			break
		}
		if f.Type == "pong" {
			continue
		}
		if f.Type == "path" {
			c.emit(Event{Err: ErrPath})
			break
		}
		if f.Peer < 2 || c.ID != 1 && f.Peer != c.ID || !c.action(f) {
			c.emit(Event{Err: ErrProtocol})
			break
		}
	}
	c.stop()
	c.conn.(*tls.Conn).NetConn().Close()
	c.mu.Lock()
	for _, s := range c.peers {
		s.stop()
		if s.conn != nil {
			s.conn.Close()
		}
	}
	c.mu.Unlock()
	c.wg.Wait()
}
func (c *Client) peer(id uint32) uint32 {
	if c.ID == 1 {
		return id
	}
	return 1
}
func (c *Client) action(f frame) bool {
	c.mu.Lock()
	defer c.mu.Unlock()
	s := c.peers[f.Peer]
	switch f.Type {
	case "left":
		if s != nil {
			s.stop()
			if s.conn != nil {
				s.conn.Close()
			}
			delete(c.peers, f.Peer)
		}
		return true
	case "commit":
		if s == nil || s.conn == nil || s.ready || s.path != f.Mode {
			return false
		}
		c.publish(f.Peer, s)
		return true
	case "offer":
		if s != nil || c.mode == "tcp" || c.private && f.Mode != "relay" || !validToken(f.Session) || !modeOK(f.Mode) || f.Mode == "tcp" || c.mode != "auto" && f.Mode != c.mode {
			return false
		}
	case "link":
		if c.mode != "tcp" && c.mode != "auto" || s != nil && s.ready {
			return false
		}
		if s != nil {
			s.stop()
			if s.conn != nil {
				s.conn.Close()
			}
		}
	default:
		return false
	}
	if !validToken(f.Token) || s == nil && len(c.peers) >= 31 {
		return false
	}
	s = &slot{}
	s.ctx, s.stop = context.WithCancel(c.ctx)
	c.peers[f.Peer] = s
	c.wg.Add(1)
	go c.connect(f, s)
	return true
}
func (c *Client) publish(id uint32, s *slot) {
	s.ready = true
	c.emit(Event{Peer: c.peer(id), Conn: s.conn, Path: s.path, RTT: s.rtt})
}
func (c *Client) connect(f frame, s *slot) {
	defer c.wg.Done()
	start := time.Now()
	if f.Type == "offer" {
		key, _ := raw.DecodeString(f.Token)
		secret, _ := raw.DecodeString(f.Session)
		t, e := udp.Connect(s.ctx, c.udpAddr, [32]byte(key), c.ID == 1, f.Mode, [32]byte(secret))
		c.mu.Lock()
		defer c.mu.Unlock()
		if s.ctx.Err() != nil {
			if t != nil {
				t.Close()
			}
			return
		}
		if e == nil {
			s.conn = t
			s.path = t.Path()
			s.rtt = t.Stats().RTT
		}
		c.send(frame{Type: "vote", Peer: f.Peer, Mode: s.path})
		return
	}
	ctx, stop := context.WithTimeout(s.ctx, 10*time.Second)
	defer stop()
	t, e := c.dial(ctx)
	if e == nil {
		abort := context.AfterFunc(s.ctx, func() { t.Close() })
		defer abort()
		t.SetDeadline(time.Now().Add(10 * time.Second))
		e = writeFrame(t, frame{Type: "data", Token: f.Token})
		if e == nil {
			var res frame
			res, e = readFrame(t)
			if e == nil && res.Type != "ok" {
				e = ErrProtocol
			}
		}
		t.SetDeadline(time.Time{})
	}
	c.mu.Lock()
	defer c.mu.Unlock()
	if e != nil || s.ctx.Err() != nil {
		if t != nil {
			t.Close()
		}
		if s.ctx.Err() == nil {
			c.emit(Event{Peer: c.peer(f.Peer), Err: ErrPath})
			c.send(frame{Type: "drop", Peer: f.Peer})
		}
		return
	}
	s.conn = t
	s.path = "tcp"
	s.rtt = time.Since(start)
	c.publish(f.Peer, s)
}
func (c *Client) Drop(peer uint32) {
	if c.ID != 1 {
		peer = c.ID
	}
	c.send(frame{Type: "drop", Peer: peer})
}

func configured(f Config) (*Client, error) {
	host, _, _ := net.SplitHostPort(f.Broker)
	tc := &tls.Config{MinVersion: tls.VersionTLS13, ServerName: host}
	if f.CA != "" {
		b, e := os.ReadFile(f.CA)
		if e != nil {
			return nil, e
		}
		tc.RootCAs = x509.NewCertPool()
		if !tc.RootCAs.AppendCertsFromPEM(b) {
			return nil, ErrDenied
		}
	}
	c := &Client{Events: make(chan Event, 128), out: make(chan frame, 128), tc: tc, broker: f.Broker, udpAddr: net.JoinHostPort(host, strconv.Itoa(f.UDPPort)), mode: f.Mode, private: f.RelayOnly, done: make(chan struct{}), peers: map[uint32]*slot{}}
	return c, nil
}
