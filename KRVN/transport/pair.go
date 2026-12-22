package transport

import (
	"context"
	"crypto/hmac"
	"crypto/rand"
	"crypto/sha256"
	"encoding/binary"
	"encoding/hex"
	"krvn/udp"
	"net"
	"net/netip"
	"strings"
	"time"
)

// Pairing codes are private bearer credentials. One host socket per guest.
const pairOffer = "KRVNP1."
const pairReply = "KRVNA1."
const pairTTL = 3 * time.Minute

type pairing struct {
	syncState chan string
	codes     chan string
}

func (c *Client) Answer(s string) bool {
	if c.pair == nil || c.ID != 1 {
		return false
	}
	select {
	case c.pair.syncState <- s:
	default:
		return false
	}
	select {
	case ok := <-c.pair.codes:
		return ok == "ok"
	case <-c.done:
		return false
	}
}
func (c *Client) Code() string {
	if c.pair == nil {
		return c.Invite
	}
	c.mu.Lock()
	defer c.mu.Unlock()
	return c.Invite
}
func (c *Client) setCode(s string) { c.mu.Lock(); c.Invite = s; c.mu.Unlock() }

func mac(k, b []byte) []byte { h := hmac.New(sha256.New, k); h.Write(b); return h.Sum(nil) }
func decodeCode(s, prefix string) ([]byte, error) {
	if !strings.HasPrefix(s, prefix) || len(s) > 271 {
		return nil, ErrInvite
	}
	b, e := raw.DecodeString(s[len(prefix):])
	if e != nil || prefix+raw.EncodeToString(b) != s {
		return nil, ErrInvite
	}
	return b, nil
}

var validPairIP = netip.Addr.IsGlobalUnicast
var pairInterfaces = net.InterfaceAddrs

func candidates(b []byte) ([]netip.AddrPort, error) {
	var out []netip.AddrPort
	if len(b) == 0 || len(b)%18 != 0 || len(b) > 90 {
		return nil, ErrInvite
	}
	for ; len(b) > 0; b = b[18:] {
		ip := netip.AddrFrom16([16]byte(b)).Unmap()
		port := binary.BigEndian.Uint16(b[16:])
		if !validPairIP(ip) || port < 1024 {
			return nil, ErrInvite
		}
		out = append(out, netip.AddrPortFrom(ip, port))
	}
	return out, nil
}
func unpackOffer(s string) ([]byte, []netip.AddrPort, error) {
	b, e := decodeCode(s, pairOffer)
	if e != nil || len(b) < 88 {
		return nil, nil, ErrInvite
	}
	exp := int64(binary.BigEndian.Uint64(b))
	if exp <= time.Now().Unix() || exp > time.Now().Add(pairTTL+time.Minute).Unix() {
		return nil, nil, ErrInvite
	}
	a, e := candidates(b[72:])
	return b, a, e
}

// ParseApp keeps broker parsing separate from the direct game extension.
func ParseApp(s string) (Invitation, error) {
	if !strings.HasPrefix(s, pairOffer) {
		return Parse(s)
	}
	b, _, e := unpackOffer(s)
	if e != nil {
		return Invitation{}, e
	}
	return Invitation{App: "EPOST14", Broker: "P2P", Pin: hex.EncodeToString(b[40:72]), Code: "P2P", Expiry: int64(binary.BigEndian.Uint64(b))}, nil
}
func gather(ctx context.Context) (*net.UDPConn, []byte, error) {
	s, e := net.ListenUDP("udp", nil)
	if e != nil {
		return nil, nil, e
	}
	port := uint16(s.LocalAddr().(*net.UDPAddr).Port)
	var b []byte
	seen := map[netip.AddrPort]bool{}
	add := func(ap netip.AddrPort) {
		if len(b) >= 90 || seen[ap] || !validPairIP(ap.Addr()) || ap.Port() < 1024 {
			return
		}
		seen[ap] = true
		ip := ap.Addr().As16()
		b = append(b, ip[:]...)
		b = binary.BigEndian.AppendUint16(b, ap.Port())
	}
	if ap, ok := mapped(ctx, s); ok {
		add(ap)
	}
	ifaces, _ := pairInterfaces()
	var v4, v6 []netip.AddrPort
	for _, a := range ifaces {
		p, e := netip.ParsePrefix(a.String())
		if e != nil {
			continue
		}
		ip := p.Addr().Unmap()
		if !validPairIP(ip) {
			continue
		}
		ap := netip.AddrPortFrom(ip, port)
		if ip.Is4() {
			v4 = append(v4, ap)
		} else if !ip.IsPrivate() {
			v6 = append(v6, ap)
		}
	}
	for len(v4)+len(v6) > 0 {
		if len(v6) > 0 {
			add(v6[0])
			v6 = v6[1:]
		}
		if len(v4) > 0 {
			add(v4[0])
			v4 = v4[1:]
		}
	}
	if len(b) == 0 || ctx.Err() != nil {
		s.Close()
		return nil, nil, ErrPath
	}
	return s, b, nil
}
func OpenPair(ctx context.Context, f Config) (*Client, error) {
	if f.RelayOnly || f.App != "EPOST14" {
		return nil, ErrDenied
	}
	c := &Client{ID: 1, Events: make(chan Event, 128), done: make(chan struct{}), pair: &pairing{make(chan string), make(chan string)}}
	c.ctx, c.stop = context.WithCancel(ctx)
	if f.Invite == "" {
		pin, e := hex.DecodeString(f.Pin)
		if e != nil || len(pin) != 32 || f.Limit < 2 || f.Limit > 32 {
			c.stop()
			return nil, ErrInvite
		}
		go c.offers(pin, f.Limit)
		return c, nil
	}
	b, peers, e := unpackOffer(f.Invite)
	if e != nil {
		c.stop()
		return nil, e
	}
	s, local, e := gather(c.ctx)
	if e != nil {
		c.stop()
		return nil, e
	}
	nonce := make([]byte, 16)
	rand.Read(nonce)
	answer := append(nonce, local...)
	tag := mac(b[8:40], append([]byte("answer"), answer...))
	c.ID = 2
	c.Invite = pairReply + raw.EncodeToString(append(answer, tag...))
	go func() {
		defer close(c.done)
		defer close(c.Events)
		c.link(s, 1, b, peers, answer)
		<-c.ctx.Done()
	}()
	return c, nil
}
func (c *Client) link(s *net.UDPConn, id uint32, b []byte, peers []netip.AddrPort, answer []byte) {
	key := [32]byte(mac(b[8:40], append([]byte("key"), answer...)))
	deadline := time.Unix(int64(binary.BigEndian.Uint64(b)), 0)
	if c.ID == 1 {
		deadline = minTime(deadline, time.Now().Add(15*time.Second))
	}
	ctx, cancel := context.WithDeadline(c.ctx, deadline)
	defer cancel()
	conn, e := udp.Pair(ctx, s, key, c.ID == 1, peers)
	if e != nil {
		if c.ID != 1 {
			id = 0
		}
		c.emit(Event{Peer: id, Err: ErrPath})
		return
	}
	if c.ID != 1 {
		c.setCode("")
	}
	context.AfterFunc(c.ctx, func() { conn.Close() })
	c.emit(Event{Peer: id, Conn: conn, Path: "direct"})
}
func minTime(a, b time.Time) time.Time {
	if a.Before(b) {
		return a
	}
	return b
}
func (c *Client) offers(pin []byte, limit int) {
	defer close(c.done)
	defer close(c.Events)
	for id := uint32(2); int(id) <= limit && c.ctx.Err() == nil; {
		s, local, e := gather(c.ctx)
		if e != nil {
			c.emit(Event{Err: e})
			return
		}
		expiry := time.Now().Add(pairTTL)
		b := binary.BigEndian.AppendUint64(nil, uint64(expiry.Unix()))
		secret := make([]byte, 32)
		rand.Read(secret)
		b = append(b, secret...)
		b = append(b, pin...)
		b = append(b, local...)
		c.setCode(pairOffer + raw.EncodeToString(b))
		timer := time.NewTimer(time.Until(expiry))
	wait:
		for {
			select {
			case <-c.ctx.Done():
				timer.Stop()
				s.Close()
				return
			case <-timer.C:
				s.Close()
				break wait
			case code := <-c.pair.syncState:
				a, e := decodeCode(code, pairReply)
				if e != nil || len(a) < 66 || time.Now().After(expiry) {
					c.pair.codes <- "invalid"
					continue
				}
				body := a[:len(a)-32]
				peers, e := candidates(body[16:])
				if e != nil || !hmac.Equal(a[len(body):], mac(secret, append([]byte("answer"), body...))) {
					c.pair.codes <- "invalid"
					continue
				}
				c.setCode("")
				c.pair.codes <- "ok"
				timer.Stop()
				c.link(s, id, b, peers, body)
				id++
				break wait
			}
		}
	}
	c.setCode("")
	<-c.ctx.Done()
}
