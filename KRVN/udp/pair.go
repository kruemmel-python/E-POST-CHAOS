package udp

import (
	"context"
	"errors"
	"net"
	"net/netip"
	"os"
	"time"
)

// Pair takes ownership of a socket previously used to gather candidates.
// Only the host nominates a path. A lost directOK is recovered by Conn.handle.
func Pair(ctx context.Context, s *net.UDPConn, key [32]byte, host bool, peers []netip.AddrPort) (*Conn, error) {
	success := false
	defer func() {
		if !success {
			s.Close()
		}
	}()
	if key == [32]byte{} || len(peers) == 0 || len(peers) > 5 {
		return nil, errInvalid
	}
	c := &Conn{socket: s, tx: makeCodec(key, "host"), rx: makeCodec(key, "guest"), changed: make(chan struct{}), wake: make(chan struct{}, 1), done: make(chan struct{}), dg: make(chan []byte, 32), send: make(map[uint64]*frame), receive: make(map[uint64][]byte), final: ^uint64(0), cwnd: 16, early: true}
	if !host {
		c.tx, c.rx = c.rx, c.tx
	}
	var buf [maxPacket + 1]byte
	start := time.Now()
	var next time.Time
	for ctx.Err() == nil {
		if !time.Now().Before(next) {
			next = time.Now().Add(350 * time.Millisecond)
			for _, a := range peers {
				s.WriteToUDPAddrPort(c.tx.pack(directProbe, nil), a)
				c.stats.DirectProbes++
			}
		}
		s.SetReadDeadline(next)
		n, a, e := s.ReadFromUDPAddrPort(buf[:])
		if errors.Is(e, os.ErrDeadlineExceeded) {
			continue
		}
		if e != nil {
			return nil, e
		}
		allowed := false
		for _, p := range peers {
			if a.Addr().Unmap() == p.Addr().Unmap() && a.Port() == p.Port() {
				allowed = true
				break
			}
		}
		if !allowed {
			continue
		}
		t, _ := c.rx.unpack(buf[:n])
		if host && t == directProbe {
			if _, e = s.WriteToUDPAddrPort(c.tx.pack(directOK, nil), a); e != nil {
				continue
			}
		} else if host || t != directOK {
			continue
		}
		c.remote = a
		c.stats.Path = "direct"
		c.stats.Decision = time.Since(start)
		c.last = time.Now()
		c.lastRx = c.last
		c.lastAck = c.last
		if e = s.SetReadDeadline(time.Time{}); e != nil {
			return nil, e
		}
		success = true
		go c.sender()
		go c.reader()
		return c, nil
	}
	return nil, ctx.Err()
}
