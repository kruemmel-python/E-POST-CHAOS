package transport

import (
	"context"
	"crypto/rand"
	"encoding/binary"
	"net"
	"net/netip"
	"os"
	"time"
)

// Optional IPv4 STUN Binding on the actual game socket. Never follow redirects.
func mapped(ctx context.Context, s *net.UDPConn) (netip.AddrPort, bool) {
	var zero netip.AddrPort
	addr := os.Getenv("EPOST_P2P_STUN")
	if addr == "" {
		return zero, false
	}
	ctx, cancel := context.WithTimeout(ctx, 1500*time.Millisecond)
	defer cancel()
	d := net.Dialer{}
	tmp, e := d.DialContext(ctx, "udp4", addr)
	if e != nil {
		return zero, false
	}
	dest := tmp.RemoteAddr().(*net.UDPAddr).AddrPort()
	tmp.Close()
	req := [20]byte{0, 1, 0, 0, 0x21, 0x12, 0xa4, 0x42}
	rand.Read(req[8:])
	defer s.SetReadDeadline(time.Time{})
	var pkt [1500]byte
	for i := 0; i < 2 && ctx.Err() == nil; i++ {
		if _, e = s.WriteToUDPAddrPort(req[:], dest); e != nil {
			break
		}
		s.SetReadDeadline(time.Now().Add(450 * time.Millisecond))
		n, from, e := s.ReadFromUDPAddrPort(pkt[:])
		if e != nil || from.Addr().Unmap() != dest.Addr().Unmap() || from.Port() != dest.Port() {
			continue
		}
		if a, ok := parseBinding(pkt[:n], req); ok {
			return a, true
		}
	}
	return zero, false
}
func parseBinding(p []byte, req [20]byte) (netip.AddrPort, bool) {
	var zero netip.AddrPort
	be := binary.BigEndian
	if len(p) < 20 || be.Uint16(p) != 0x101 || int(be.Uint16(p[2:])) != len(p)-20 || [16]byte(p[4:]) != [16]byte(req[4:]) {
		return zero, false
	}
	for p = p[20:]; len(p) >= 4; {
		n := int(be.Uint16(p[2:]))
		step := 4 + ((n + 3) &^ 3)
		if step > len(p) {
			break
		}
		if be.Uint16(p) == 0x20 && n == 8 && p[5] == 1 {
			port := be.Uint16(p[6:]) ^ 0x2112
			ip := [4]byte(p[8:])
			for i := range ip {
				ip[i] ^= req[4+i]
			}
			return netip.AddrPortFrom(netip.AddrFrom4(ip), port), true
		}
		p = p[step:]
	}
	return zero, false
}
