// Package udp provides a pair-scoped UDP path. Keys are single-use and
// provisioned by an authenticated control session, never sent on this socket.
package udp

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/hkdf"
	"crypto/rand"
	"crypto/sha256"
	"crypto/subtle"
	"encoding/binary"
	"errors"
	"net"
	"net/netip"
	"sync"
	"time"
)

const (
	hello byte = iota + 1
	challenge
	proof
	ready
	relayProbe
	relayOK
	directProbe
	directOK
	segment
	receipt
	message
	ping
	pong
	finish
	finished
	channels
)
const (
	maxPacket = 1200
	overhead  = 16 + 1 + 8 + 28
	maxBody   = maxPacket - overhead
)

var be = binary.BigEndian
var errInvalid = errors.New("krvn: invalid UDP session")

type window struct {
	top  uint64
	seen [512]uint64
}

func (w *window) take(n uint64) bool {
	if n == 0 || (n < w.top && w.top-n >= 512) || w.seen[n%512] == n {
		return false
	}
	w.seen[n%512] = n
	if n > w.top {
		w.top = n
	}
	return true
}

type codec struct {
	a     cipher.AEAD
	id    [16]byte
	tx    [channels]uint64
	rx    [channels]window
	count uint64
}

func makeCodec(key [32]byte, label string) *codec {
	b, err := hkdf.Key(sha256.New, key[:], nil, "krvn/udp/v1/"+label, 48)
	if err != nil {
		panic(err)
	}
	block, err := aes.NewCipher(b[:32])
	if err != nil {
		panic(err)
	}
	a, err := cipher.NewGCMWithRandomNonce(block)
	if err != nil {
		panic(err)
	}
	return &codec{a: a, id: [16]byte(b[32:])}
}
func (c *codec) pack(t byte, b []byte) []byte {
	if t == 0 || t >= channels || len(b) > maxBody || c.count >= 1<<31 {
		return nil
	}
	h := make([]byte, 25, overhead+len(b))
	copy(h, c.id[:])
	h[16] = t
	c.tx[t]++
	c.count++
	be.PutUint64(h[17:], c.tx[t])
	return c.a.Seal(h, nil, b, h)
}
func (c *codec) unpack(p []byte) (byte, []byte) {
	if len(p) < overhead || len(p) > maxPacket || [16]byte(p[:16]) != c.id {
		return 0, nil
	}
	t := p[16]
	if t == 0 || t >= channels {
		return 0, nil
	}
	b, e := c.a.Open(nil, nil, p[25:], p[:25])
	if e != nil || !c.rx[t].take(be.Uint64(p[17:25])) {
		return 0, nil
	}
	return t, b
}

type member struct {
	in, out          *codec
	peer             *member
	addr             netip.AddrPort
	token            [32]byte
	verified, direct bool
	rate             quota
	pending          netip.AddrPort
	challengeToken   [32]byte
	expires          time.Time
}
type quota struct {
	epoch          time.Time
	packets, bytes int
}

func (q *quota) allow(now time.Time, size, limit int) bool {
	if now.Sub(q.epoch) >= time.Second {
		*q = quota{epoch: now}
	}
	q.packets++
	q.bytes += size
	return q.packets <= limit && q.bytes <= limit*700
}

type Relay struct {
	socket *net.UDPConn
	sync.Mutex
	pairs     map[[32]byte]*member
	byID      map[[16]byte]*member
	global    quota
	done      chan struct{}
	forwarded uint64
}

func Listen(address string) (*Relay, error) {
	a, e := net.ResolveUDPAddr("udp", address)
	if e != nil {
		return nil, e
	}
	s, e := net.ListenUDP("udp", a)
	if e != nil {
		return nil, e
	}
	r := &Relay{socket: s, pairs: make(map[[32]byte]*member), byID: make(map[[16]byte]*member), done: make(chan struct{})}
	go r.loop()
	return r, nil
}
func (r *Relay) Addr() net.Addr { return r.socket.LocalAddr() }
func (r *Relay) Close() error {
	e := r.socket.Close()
	<-r.done
	if errors.Is(e, net.ErrClosed) {
		return nil
	}
	return e
}
func (r *Relay) Forwarded() uint64 { r.Lock(); defer r.Unlock(); return r.forwarded }
func (r *Relay) Add(key [32]byte, direct bool, hostSecret, guestSecret [32]byte) error {
	r.Lock()
	defer r.Unlock()
	z := [32]byte{}
	if key == z || hostSecret == guestSecret || key == hostSecret || key == guestSecret || hostSecret == z || guestSecret == z || len(r.pairs) >= 1024 || r.pairs[key] != nil {
		return errInvalid
	}
	build := func(k [32]byte) *member {
		return &member{direct: direct, in: makeCodec(k, "up"), out: makeCodec(k, "down")}
	}
	a, b := build(hostSecret), build(guestSecret)
	if r.byID[a.in.id] != nil || r.byID[b.in.id] != nil {
		return errInvalid
	}
	a.peer = b
	b.peer = a
	r.pairs[key] = a
	r.byID[a.in.id] = a
	r.byID[b.in.id] = b
	return nil
}
func (r *Relay) Remove(key [32]byte) {
	r.Lock()
	defer r.Unlock()
	if m := r.pairs[key]; m != nil {
		delete(r.byID, m.in.id)
		delete(r.byID, m.peer.in.id)
		delete(r.pairs, key)
	}
}
func (r *Relay) loop() {
	defer close(r.done)
	var buf [maxPacket + 1]byte
	var diagnostics quota
	for {
		n, addr, e := r.socket.ReadFromUDPAddrPort(buf[:])
		if e != nil {
			if errors.Is(e, net.ErrClosed) {
				return
			}
			continue
		}
		if n == 20 && diagnostics.allow(time.Now(), 44, 32) {
			if answer := binding(buf[:n], addr); answer != nil {
				r.socket.WriteToUDPAddrPort(answer, addr)
			}
			continue
		}
		if n < overhead || n > maxPacket {
			continue
		}
		addr = netip.AddrPortFrom(addr.Addr().Unmap(), addr.Port())
		r.Lock()
		r.handle(addr, buf[:n])
		r.Unlock()
	}
}
func (r *Relay) send(m *member, t byte, b []byte) {
	if data := m.out.pack(t, b); data != nil {
		r.socket.WriteToUDPAddrPort(data, m.addr)
	}
}
func (r *Relay) handle(addr netip.AddrPort, p []byte) {
	now := time.Now()
	m := r.byID[[16]byte(p[:16])]
	if m == nil || !r.global.allow(now, len(p), 250000) || !m.rate.allow(now, len(p), 30000) {
		return
	}
	if m.addr.IsValid() && m.addr != addr {
		// Keep the existing route until the new address proves reachability.
		if !m.verified || (p[16] != hello && p[16] != proof) {
			return
		}
		t, b := m.in.unpack(p)
		if t == hello && len(p) == maxPacket {
			m.pending = addr
			m.expires = now.Add(3 * time.Second)
			rand.Read(m.challengeToken[:])
			r.socket.WriteToUDPAddrPort(m.out.pack(challenge, m.challengeToken[:]), addr)
			return
		}
		if t != proof || m.pending != addr || !now.Before(m.expires) || subtle.ConstantTimeCompare(b, m.challengeToken[:]) != 1 {
			return
		}
		m.addr = addr
		m.pending = netip.AddrPort{}
		r.announce(m)
		return
	}
	t, b := m.in.unpack(p)
	if t == hello && len(p) == maxPacket {
		if !m.addr.IsValid() {
			m.addr = addr
			rand.Read(m.token[:])
		}
		if !m.verified {
			r.send(m, challenge, m.token[:])
			return
		}
	} else if t == proof && subtle.ConstantTimeCompare(b, m.token[:]) == 1 && m.addr.IsValid() {
		m.verified = true
	} else {
		if !m.verified || !m.peer.verified {
			return
		}
		switch t {
		case relayProbe, relayOK, segment, receipt, message, ping, pong, finish, finished:
			r.send(m.peer, t, b)
			r.forwarded++
		}
		return
	}
	r.announce(m)
}
func (r *Relay) announce(m *member) {
	if m.verified && m.peer.verified {
		for _, a := range []*member{m, m.peer} {
			var candidate []byte
			if a.direct && a.addr.Addr().BitLen() == a.peer.addr.Addr().BitLen() {
				candidate, _ = a.peer.addr.MarshalBinary()
			}
			r.send(a, ready, candidate)
		}
	}
}
