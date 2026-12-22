package transport

import (
	"context"
	"crypto/pbkdf2"
	"crypto/sha256"
	"crypto/subtle"
	"crypto/tls"
	"krvn/udp"
	"net"
	"sync"
	"sync/atomic"
	"time"
	"unicode/utf8"
)

type Server struct {
	TLS     *tls.Config
	UDP     *udp.Relay
	Limit   int
	TTL     time.Duration
	mu      sync.Mutex
	rooms   map[string]*room
	claims  map[string]succession
	tickets map[string]chan net.Conn
	active  map[net.Conn]bool
	sources map[string]*source
	kdf     chan struct{}
	waiting chan struct{}
	wg      sync.WaitGroup
	Total   atomic.Uint64
	bytes   quota
}
type quota struct {
	window time.Time
	used   int
}

func (q *quota) allow(n, max int) bool {
	if time.Since(q.window) >= time.Second {
		q.window = time.Now()
		q.used = 0
	}
	if n > max-q.used {
		return false
	}
	q.used += n
	return true
}

type source struct {
	open                      int
	dial, join, browse, bytes quota
}
type room struct {
	listing          *Listing
	successor        string
	code, token, app string
	limit            int
	next             uint32
	expiry           time.Time
	salt, hash       []byte
	members          map[uint32]*member
	bytes            quota
}
type member struct {
	conn   net.Conn
	id     uint32
	mode   string
	policy bool
	r      *room
	out    chan frame
	done   chan struct{}
	votes  chan frame
	src    *source
}
type ticket struct {
	token string
	ch    chan net.Conn
}

func (m *member) send(f frame) bool {
	select {
	case <-m.done:
		return false
	default:
	}
	select {
	case m.out <- f:
		return true
	default:
		return false
	}
}
func (s *Server) Serve(ctx context.Context, l net.Listener) error {
	if s.TLS == nil {
		return ErrProtocol
	}
	if s.Limit == 0 {
		s.Limit = 32
	}
	if s.TTL == 0 {
		s.TTL = 2 * time.Hour
	}
	if s.Limit < 2 || s.Limit > 32 || s.TTL < time.Second || s.TTL > maxTTL {
		return ErrProtocol
	}
	s.rooms = map[string]*room{}
	s.claims = map[string]succession{}
	s.tickets = map[string]chan net.Conn{}
	s.active = map[net.Conn]bool{}
	s.sources = map[string]*source{}
	s.kdf = make(chan struct{}, 2)
	s.waiting = make(chan struct{}, 16)
	tc := s.TLS.Clone()
	tc.MinVersion = tls.VersionTLS13
	stop := context.AfterFunc(ctx, func() { l.Close() })
	defer stop()
	var global quota
	defer func() {
		l.Close()
		s.mu.Lock()
		for c := range s.active {
			c.Close()
		}
		s.mu.Unlock()
		s.wg.Wait()
	}()
	for {
		c, e := l.Accept()
		if e != nil {
			if ctx.Err() != nil {
				return nil
			}
			return e
		}
		host, _, _ := net.SplitHostPort(c.RemoteAddr().String())
		s.mu.Lock()
		src := s.sources[host]
		if src == nil && len(s.sources) < 4096 {
			src = &source{}
			s.sources[host] = src
		}
		if src == nil || len(s.active) >= 1024 || src.open >= 128 || !global.allow(1, 512) || !src.dial.allow(1, 128) {
			for ip, v := range s.sources {
				if v.open == 0 && time.Since(v.dial.window) > 5*time.Second {
					delete(s.sources, ip)
				}
			}
			s.mu.Unlock()
			c.Close()
			continue
		}
		s.active[c] = true
		src.open++
		s.mu.Unlock()
		s.wg.Add(1)
		go func() {
			defer s.wg.Done()
			defer func() { c.Close(); s.mu.Lock(); delete(s.active, c); src.open--; s.mu.Unlock() }()
			c.SetDeadline(time.Now().Add(8 * time.Second))
			t := tls.Server(c, tc)
			f, e := readFrame(t)
			if e != nil {
				return
			}
			if f.Type == "data" {
				s.mu.Lock()
				ch := s.tickets[f.Token]
				delete(s.tickets, f.Token)
				s.mu.Unlock()
				if ch == nil {
					return
				}
				a := &attached{Conn: t, closed: make(chan struct{})}
				select {
				case ch <- a:
				case <-time.After(5 * time.Second):
					return
				}
				select {
				case <-a.closed:
				case <-ctx.Done():
				}
				return
			}
			if f.Type == "browse" {
				s.directory(t, f, src)
				return
			}
			s.control(t, f, src)
		}()
	}
}

type attached struct {
	net.Conn
	closed chan struct{}
	once   sync.Once
}

func (a *attached) Close() error { a.once.Do(func() { close(a.closed) }); return nil }
func (s *Server) derive(p string, salt []byte) ([]byte, error) {
	select {
	case s.waiting <- struct{}{}:
	default:
		return nil, ErrBusy
	}
	timer := time.NewTimer(4 * time.Second)
	defer timer.Stop()
	select {
	case s.kdf <- struct{}{}:
		<-s.waiting
		defer func() { <-s.kdf }()
	case <-timer.C:
		<-s.waiting
		return nil, ErrBusy
	}
	return pbkdf2.Key(sha256.New, p, salt, 600000, 32)
}
func (s *Server) register(m *member, f frame) string {
	if !modeOK(f.Mode) || !id(f.App, 64) || len(f.Password) > 128 || !utf8.ValidString(f.Password) {
		return "denied"
	}
	s.mu.Lock()
	if !m.src.join.allow(1, 48) {
		s.mu.Unlock()
		return "busy"
	}
	s.mu.Unlock()
	if f.Type == "create" {
		if f.Limit < 2 || f.Limit > 32 || f.Mode == "direct" && f.Policy {
			return "denied"
		}
		r := &room{code: alias(), token: randomToken(), app: f.App, limit: min(f.Limit, s.Limit), expiry: time.Now().Add(s.TTL), next: 1, members: map[uint32]*member{1: m}}
		if f.Directory != nil {
			if !f.Directory.Valid() || !id(f.Directory.Pin, 128) {
				return "denied"
			}
			r.listing = f.Directory
		}
		if f.Password != "" {
			salt := randomKey()
			r.salt = salt[:]
			var e error
			r.hash, e = s.derive(f.Password, r.salt)
			if e != nil {
				return "busy"
			}
		}
		m.id = 1
		m.r = r
		s.mu.Lock()
		defer s.mu.Unlock()
		if len(s.rooms) >= 256 {
			return "busy"
		}
		if !s.assign(r, f) {
			return "denied"
		}
		s.rooms[r.code] = r
		return ""
	}
	short := f.Type == "short"
	if !validAlias(f.Code) || (!short && (f.Type != "join" || !validToken(f.Token))) {
		return "denied"
	}
	s.mu.Lock()
	r := s.rooms[f.Code]
	s.mu.Unlock()
	if r == nil || r.app != f.App || short && r.listing == nil || !short && subtle.ConstantTimeCompare([]byte(f.Token), []byte(r.token)) != 1 {
		return "denied"
	}
	if len(r.hash) > 0 {
		hash, e := s.derive(f.Password, r.salt)
		if e != nil {
			return "busy"
		}
		if subtle.ConstantTimeCompare(hash, r.hash) != 1 {
			return "denied"
		}
	}
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.rooms[r.code] != r || !time.Now().Before(r.expiry) || r.next == ^uint32(0) {
		return "denied"
	}
	if len(r.members) >= r.limit {
		return "full"
	}
	h := r.members[1]
	mode, ok := negotiate(h.mode, m.mode, h.policy || m.policy)
	if !ok || s.UDP == nil && (mode == "direct" || mode == "relay") {
		return "path"
	}
	r.next++
	m.id = r.next
	m.r = r
	r.members[m.id] = m
	return ""
}
func (s *Server) control(c net.Conn, f frame, src *source) {
	m := &member{conn: c, mode: f.Mode, policy: f.Policy, out: make(chan frame, 128), done: make(chan struct{}), votes: make(chan frame, 2), src: src}
	if code := s.register(m, f); code != "" {
		writeFrame(c, frame{Type: code})
		return
	}
	r := m.r
	defer func() {
		close(m.done)
		s.mu.Lock()
		defer s.mu.Unlock()
		if m.id == 1 {
			delete(s.rooms, r.code)
			s.prune()
			if r.successor != "" && len(s.claims) < 2048 {
				s.claims[r.code] = succession{r.app, r.successor, time.Now().Add(90 * time.Second)}
			}
			for id, g := range r.members {
				if id != 1 {
					kill(g)
				}
			}
		} else {
			delete(r.members, m.id)
			r.members[1].send(frame{Type: "left", Peer: m.id})
		}
	}()
	reply := frame{Type: "ready", Peer: m.id, Code: r.code, Token: r.token, Expiry: r.expiry.Unix()}
	if m.id == 1 {
		reply.Successor = r.successor
	}
	if f.Type == "short" {
		reply.Session = r.listing.Pin
		s.mu.Lock()
		reply.Policy = r.members[1].policy
		s.mu.Unlock()
	}
	if writeFrame(c, reply) != nil {
		return
	}
	c.SetDeadline(time.Time{})
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		for {
			select {
			case <-m.done:
				return
			case msg := <-m.out:
				c.SetWriteDeadline(time.Now().Add(5 * time.Second))
				if writeFrame(c, msg) != nil {
					kill(m)
					return
				}
			}
		}
	}()
	if m.id != 1 {
		s.mu.Lock()
		h := r.members[1]
		s.mu.Unlock()
		s.wg.Add(1)
		go func() { defer s.wg.Done(); defer func() { kill(m) }(); s.pair(h, m) }()
	}
	var rate quota
	for {
		deadline := time.Now().Add(45 * time.Second)
		if r.expiry.Before(deadline) {
			deadline = r.expiry
		}
		c.SetReadDeadline(deadline)
		msg, e := readFrame(c)
		if e != nil || !rate.allow(1, 100) {
			return
		}
		switch msg.Type {
		case "update":
			if m.id != 1 || r.listing == nil || msg.Limit < 0 || msg.Limit > 9999 {
				return
			}
			s.mu.Lock()
			r.listing.Game = msg.Limit
			r.listing.SpectatorOnly = msg.Policy
			s.mu.Unlock()
		case "ping":
			if !m.send(frame{Type: "pong"}) {
				return
			}
		case "leave":
			return
		case "vote", "drop":
			s.mu.Lock()
			g := r.members[msg.Peer]
			s.mu.Unlock()
			if g == nil || g.id == 1 || m.id != 1 && g != m {
				continue
			}
			if msg.Type == "drop" {
				kill(g)
				continue
			}
			msg.Peer = m.id
			select {
			case g.votes <- msg:
			default:
				kill(g)
			}
		default:
			return
		}
	}
}

func kill(m *member) { m.conn.(*tls.Conn).NetConn().Close() }
func (s *Server) pair(h, g *member) {
	private := h.policy || g.policy
	mode, _ := negotiate(h.mode, g.mode, private)
	if mode != "tcp" && s.UDP != nil {
		k, a, b := randomKey(), randomKey(), randomKey()
		if e := s.UDP.Add(k, !private && mode != "relay", a, b); e != nil {
			return
		}
		defer s.UDP.Remove(k)
		request := mode
		if private {
			request = "relay"
		}
		offer := func(m *member, secret [32]byte) bool {
			return m.send(frame{Type: "offer", Peer: g.id, Mode: request, Token: raw.EncodeToString(k[:]), Session: raw.EncodeToString(secret[:]), Policy: private})
		}
		if !offer(h, a) || !offer(g, b) {
			return
		}
		votes := map[uint32]string{}
		timeout := time.NewTimer(6 * time.Second)
		defer timeout.Stop()
		for len(votes) < 2 {
			select {
			case <-h.done:
				return
			case <-g.done:
				return
			case <-timeout.C:
				return
			case v := <-g.votes:
				if _, seen := votes[v.Peer]; seen {
					return
				}
				votes[v.Peer] = v.Mode
			}
		}
		chosen := votes[1]
		if chosen == votes[g.id] && (chosen == "direct" && !private || chosen == "relay") && (mode == "auto" || mode == chosen) {
			if !h.send(frame{Type: "commit", Peer: g.id, Mode: chosen}) || !g.send(frame{Type: "commit", Peer: g.id, Mode: chosen}) {
				return
			}
			select {
			case <-h.done:
			case <-g.done:
			}
			return
		}
		if mode != "auto" {
			g.send(frame{Type: "path"})
			return
		}
	}
	a := ticket{randomToken(), make(chan net.Conn)}
	b := ticket{randomToken(), make(chan net.Conn)}
	s.mu.Lock()
	s.tickets[a.token] = a.ch
	s.tickets[b.token] = b.ch
	s.mu.Unlock()
	defer func() { s.mu.Lock(); delete(s.tickets, a.token); delete(s.tickets, b.token); s.mu.Unlock() }()
	if !h.send(frame{Type: "link", Peer: g.id, Token: a.token}) || !g.send(frame{Type: "link", Peer: g.id, Token: b.token}) {
		return
	}
	var x, y net.Conn
	t := time.NewTimer(10 * time.Second)
	defer t.Stop()
	for x == nil || y == nil {
		select {
		case <-h.done:
			return
		case <-g.done:
			return
		case <-t.C:
			return
		case x = <-a.ch:
			defer x.Close()
		case y = <-b.ch:
			defer y.Close()
		}
	}
	if writeFrame(x, frame{Type: "ok"}) != nil || writeFrame(y, frame{Type: "ok"}) != nil {
		return
	}
	x.SetDeadline(time.Time{})
	y.SetDeadline(time.Time{})
	done := make(chan struct{}, 2)
	pump := func(dst, src net.Conn, from *member) {
		defer s.wg.Done()
		defer func() { done <- struct{}{} }()
		var q quota
		buf := make([]byte, 32768)
		for {
			n, e := src.Read(buf)
			if n > 0 {
				if !s.budget(&q, from, g, n) {
					return
				}
				dst.SetWriteDeadline(time.Now().Add(10 * time.Second))
				sent, err := dst.Write(buf[:n])
				s.Total.Add(uint64(sent))
				if err != nil || sent != n {
					return
				}
			}
			if e != nil {
				return
			}
		}
	}
	s.wg.Add(2)
	go pump(y, x, h)
	go pump(x, y, g)
	select {
	case <-h.done:
	case <-g.done:
	case <-done:
	}
}

// budget holds only the current read chunk. No reservation is debited unless
// all four windows admit it; competing pairs remain independent during waits.
func (s *Server) budget(peer *quota, from, g *member, n int) bool {
	deadline := time.Now().Add(10 * time.Second)
	for {
		s.mu.Lock()
		limits := [4]int{16 << 20, 128 << 20, 128 << 20, 512 << 20}
		buckets := [4]*quota{peer, &from.src.bytes, &g.r.bytes, &s.bytes}
		now := time.Now()
		var resume time.Time
		for i, q := range buckets {
			if now.Sub(q.window) >= time.Second {
				q.window = now
				q.used = 0
			}
			if n > limits[i]-q.used {
				end := q.window.Add(time.Second)
				if end.After(resume) {
					resume = end
				}
			}
		}
		if resume.IsZero() {
			for _, q := range buckets {
				q.used += n
			}
			s.mu.Unlock()
			return true
		}
		s.mu.Unlock()
		if resume.After(deadline) {
			return false
		}
		select {
		case <-from.done:
			return false
		case <-g.done:
			return false
		case <-time.After(time.Until(resume)):
		}
	}
}
