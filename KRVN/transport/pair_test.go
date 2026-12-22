package transport

import (
	"bytes"
	"context"
	"io"
	"krvn/udp"
	"net"
	"net/netip"
	"strings"
	"testing"
	"time"
)

func TestPair(t *testing.T) {
	for _, v6 := range []bool{false, true} {
		t.Run(map[bool]string{true: "IPv6", false: "IPv4"}[v6], func(t *testing.T) {
			old := validPairIP
			defer func() { pairInterfaces = net.InterfaceAddrs }()
			pairInterfaces = func() ([]net.Addr, error) {
				return []net.Addr{&net.IPNet{IP: net.IPv4(127, 0, 0, 1), Mask: net.CIDRMask(8, 32)}, &net.IPNet{IP: net.IPv6loopback, Mask: net.CIDRMask(128, 128)}}, nil
			}
			defer func() { validPairIP = old }()
			validPairIP = func(ip netip.Addr) bool { return ip.IsLoopback() && ip.Is6() == v6 }
			checkPair(t)
		})
	}
}
func checkPair(t *testing.T) {
	t.Setenv("EPOST_P2P_STUN", "")
	ctx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()
	h, e := OpenPair(ctx, Config{App: "EPOST14", Pin: strings.Repeat("AB", 32), Limit: 4})
	if e != nil {
		t.Fatal(e)
	}
	defer h.Close()
	for i := 2; i <= 4; i++ {
		for h.Code() == "" && ctx.Err() == nil {
			time.Sleep(time.Millisecond)
		}
		code := h.Code()
		v, e := ParseApp(code)
		if e != nil || v.Pin != strings.Repeat("ab", 32) {
			t.Fatal(e)
		}
		g, e := OpenPair(ctx, Config{App: v.App, Invite: code})
		if e != nil {
			t.Fatal(e)
		}
		defer g.Close()
		ans := g.Code()
		if h.Answer(ans+"X") || !h.Answer(ans) || h.Answer(ans) {
			t.Fatal("answer validation")
		}
		get := func(c *Client, id int) *udp.Conn {
			select {
			case ev := <-c.Events:
				if ev.Err != nil || int(ev.Peer) != id {
					t.Fatal(ev.Err)
				}
				return ev.Conn.(*udp.Conn)
			case <-ctx.Done():
				t.Fatal(ctx.Err())
				return nil
			}
		}
		a, b := get(h, i), get(g, 1)
		a.SetDeadline(time.Now().Add(2 * time.Second))
		b.SetDeadline(time.Now().Add(2 * time.Second))
		payload := bytes.Repeat([]byte{byte(i)}, 8192)
		if _, e = a.Write(payload); e != nil {
			t.Fatal(e)
		}
		out := make([]byte, len(payload))
		if _, e = io.ReadFull(b, out); e != nil || !bytes.Equal(out, payload) {
			t.Fatal(e)
		}
		if e = b.SendDatagram([]byte("voice")); e != nil {
			t.Fatal(e)
		}
		if p, e := a.ReceiveDatagram(ctx); e != nil || string(p) != "voice" {
			t.Fatal(e)
		}
	}
}

func TestBinding(t *testing.T) {
	req := [20]byte{0, 1, 0, 0, 0x21, 0x12, 0xa4, 0x42, 1, 2, 3, 4}
	resp := append([]byte{1, 1, 0, 12}, req[4:]...)
	resp = append(resp, 0, 32, 0, 8, 0, 1, 0x12^0x21, 0x34^0x12, 203^0x21, 0^0x12, 113^0xa4, 7^0x42)
	a, ok := parseBinding(resp, req)
	if !ok || a.String() != "203.0.113.7:4660" {
		t.Fatal(a)
	}
	for i := range resp {
		if _, ok := parseBinding(resp[:i], req); ok {
			t.Fatal("truncated packet")
		}
	}
	req[10]++
	if _, ok := parseBinding(resp, req); ok {
		t.Fatal("wrong transaction")
	}
}
func TestRejectPair(t *testing.T) {
	for _, s := range []string{"KRVNP1.", "KRVNP1." + strings.Repeat("A", 150), "KRVNP1." + strings.Repeat("A", 300), "KRVNA1.test"} {
		if _, e := ParseApp(s); e == nil {
			t.Fatal("bad invite")
		}
	}
	if _, e := OpenPair(context.Background(), Config{RelayOnly: true, App: "EPOST14"}); e == nil {
		t.Fatal("privacy policy")
	}
}

func TestSTUNSameSocket(t *testing.T) {
	srv, e := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1)})
	if e != nil {
		t.Fatal(e)
	}
	defer srv.Close()
	t.Setenv("EPOST_P2P_STUN", srv.LocalAddr().String())
	s, e := net.ListenUDP("udp", nil)
	if e != nil {
		t.Fatal(e)
	}
	defer s.Close()
	go func() {
		var req [20]byte
		n, addr, e := srv.ReadFromUDPAddrPort(req[:])
		if e != nil || n != 20 {
			return
		}
		p := addr.Port() ^ 0x2112
		response := append([]byte{1, 1, 0, 12}, req[4:]...)
		response = append(response, 0, 32, 0, 8, 0, 1, byte(p>>8), byte(p), 203^0x21, 0^0x12, 113^0xa4, 7^0x42)
		srv.WriteToUDPAddrPort(response, addr)
	}()
	ap, ok := mapped(context.Background(), s)
	if !ok || int(ap.Port()) != s.LocalAddr().(*net.UDPAddr).Port || ap.Addr().String() != "203.0.113.7" {
		t.Fatal(ap)
	}
}
