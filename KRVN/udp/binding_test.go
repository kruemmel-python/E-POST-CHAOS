package udp

import (
	"bytes"
	"context"
	"crypto/rand"
	"io"
	"net"
	"net/netip"
	"sync/atomic"
	"testing"
	"time"
)

func TestBinding(t *testing.T) {
	for _, address := range []string{"127.0.0.1:0", "[::1]:0"} {
		r, e := Listen(address)
		if e != nil {
			t.Fatal(e)
		}
		defer r.Close()
		c, e := net.DialUDP("udp", nil, r.Addr().(*net.UDPAddr))
		if e != nil {
			t.Fatal(e)
		}
		defer c.Close()
		p := make([]byte, 20)
		p[1] = 1
		be.PutUint32(p[4:], 0x2112a442)
		rand.Read(p[8:])
		c.SetDeadline(time.Now().Add(time.Second))
		if _, e = c.Write(p); e != nil {
			t.Fatal(e)
		}
		b := make([]byte, 64)
		n, e := c.Read(b)
		if e != nil {
			t.Fatal(e)
		}
		a := c.LocalAddr().(*net.UDPAddr).AddrPort()
		ip := a.Addr().Unmap().AsSlice()
		if n != 28+len(ip) || be.Uint16(b) != 0x101 || !bytes.Equal(b[4:20], p[4:]) || be.Uint16(b[20:]) != 0x20 || be.Uint16(b[26:])^0x2112 != a.Port() {
			t.Fatal("header or port")
		}
		for i, v := range ip {
			if v != b[28+i]^p[4+i] {
				t.Fatal("address")
			}
		}
		p[4] = 0
		if binding(p, a) != nil {
			t.Fatal("invalid cookie")
		}
	}
}

// Change the real UDP source port while keeping the connecting endpoint alive.
type roaming struct{ s atomic.Pointer[net.UDPConn] }

func (r *roaming) LocalAddr() net.Addr               { return r.s.Load().LocalAddr() }
func (r *roaming) SetReadDeadline(t time.Time) error { return r.s.Load().SetReadDeadline(t) }
func (r *roaming) Close() error                      { return r.s.Load().Close() }
func (r *roaming) WriteToUDPAddrPort(b []byte, a netip.AddrPort) (int, error) {
	return r.s.Load().WriteToUDPAddrPort(b, a)
}
func (r *roaming) ReadFromUDPAddrPort(b []byte) (int, netip.AddrPort, error) {
	for {
		current := r.s.Load()
		n, a, e := current.ReadFromUDPAddrPort(b)
		if current == r.s.Load() {
			return n, a, e
		}
	}
}
func TestRoam(t *testing.T) {
	for _, mode := range []string{"direct", "relay"} {
		t.Run(mode, func(t *testing.T) {
			r, e := Listen("127.0.0.1:0")
			if e != nil {
				t.Fatal(e)
			}
			defer r.Close()
			var key, h, g [32]byte
			rand.Read(key[:])
			rand.Read(h[:])
			rand.Read(g[:])
			if e = r.Add(key, mode == "direct", h, g); e != nil {
				t.Fatal(e)
			}
			defer r.Remove(key)
			ctx, cancel := context.WithTimeout(t.Context(), 12*time.Second)
			defer cancel()
			var hosts [2]*Conn
			var errs [2]error
			var link roaming
			done := make(chan bool, 2)
			for i, secret := range [][32]byte{h, g} {
				go func() {
					hosts[i], errs[i] = connect(ctx, r.Addr().String(), key, i == 0, mode, secret, func(raw *net.UDPConn) socket {
						if i == 0 {
							link.s.Store(raw)
							return &link
						}
						return raw
					})
					done <- true
				}()
			}
			<-done
			<-done
			for i, c := range hosts {
				if errs[i] != nil {
					t.Fatal(errs[i])
				}
				defer c.Close()
				c.SetDeadline(time.Now().Add(10 * time.Second))
			}
			moved, e := net.ListenUDP("udp4", nil)
			if e != nil {
				t.Fatal(e)
			}
			link.s.Swap(moved).Close()
			for i, c := range hosts {
				data := []byte("Portwechsel")
				if _, e = c.Write(data); e != nil {
					t.Fatal(e)
				}
				b := make([]byte, len(data))
				if _, e = io.ReadFull(hosts[1-i], b); e != nil || !bytes.Equal(data, b) {
					t.Fatal(e)
				}
			}
			if mode == "direct" && hosts[1].RemoteAddr().(*net.UDPAddr).Port != moved.LocalAddr().(*net.UDPAddr).Port {
				t.Fatal("stale port")
			}
			if mode == "relay" && (hosts[0].Stats().DirectPackets != 0 || hosts[1].Stats().DirectPackets != 0) {
				t.Fatal("relay policy")
			}
		})
	}
}
