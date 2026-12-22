package udp

import "net/netip"

// RFC 8489 Binding subset for a bare UDP request, without optional attributes.
// The broker serves only diagnostics. Game candidate exchange uses its own
// authenticated readiness messages and never accepts candidates from STUN.
func binding(p []byte, a netip.AddrPort) []byte {
	if len(p) != 20 || be.Uint16(p) != 1 || be.Uint16(p[2:]) != 0 || be.Uint32(p[4:]) != 0x2112a442 || !a.IsValid() || a.Port() == 0 || a.Addr().IsMulticast() || a.Addr().IsUnspecified() {
		return nil
	}
	ip := a.Addr().Unmap().AsSlice()
	b := make([]byte, 28+len(ip))
	be.PutUint16(b, 0x0101)
	be.PutUint16(b[2:], uint16(len(b)-20))
	copy(b[4:20], p[4:])
	be.PutUint16(b[20:], 0x0020)
	be.PutUint16(b[22:], uint16(len(ip)+4))
	b[25] = 1
	if len(ip) == 16 {
		b[25] = 2
	}
	be.PutUint16(b[26:], a.Port()^0x2112)
	for i, v := range ip {
		b[28+i] = v ^ p[4+i]
	}
	return b
}
