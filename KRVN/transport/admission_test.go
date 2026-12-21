package transport

import (
	"bytes"
	"crypto/sha256"
	"io"
	"net"
	"strings"
	"sync"
	"testing"
	"time"
)

func reject(t *testing.T, f Config, want error) {
	t.Helper()
	cl, e := Open(t.Context(), f)
	if cl != nil {
		cl.Close()
		t.Fatal("unexpected success")
	}
	if e == nil || want != nil && e != want {
		t.Fatalf("expected %v got %v", want, e)
	}
}
func TestP01(t *testing.T) {
	v := Invitation{"[::1]:47935", 47935, "test", "pin", alias(), randomToken(), time.Now().Add(time.Hour).Unix(), true}
	s := v.FormatInvite()
	if w, e := Parse(s); e != nil || w != v {
		t.Fatal("invite roundtrip")
	}
	for i := range s {
		if _, e := Parse(s[:i]); e == nil {
			t.Fatal("invite prefix accepted")
		}
	}
	for _, invalid := range []string{"KRVN2." + s[6:], s + "=", s + "AA", strings.Repeat("a", 8192), "KRVN1.e30", v.Code} {
		if _, e := Parse(invalid); e == nil {
			t.Fatal("bad invite accepted")
		}
	}
	for _, host := range []string{"example.org", "host:-1", "1.2.3.4:0001", "https://bad:80", "evil/path:80", "[::]:443", "bad.:80", "example.org:65536", "[fe80::1%12]:443", "0.0.0.0:123", "255.0.0.0.0:443", "127.1:123", "[::ffff:127.0.0.1]:4", "internal@host:80"} {
		if endpoint(host) != 0 {
			t.Fatal(host)
		}
	}
	v.Expiry = 1
	if _, e := Parse(v.FormatInvite()); e == nil {
		t.Fatal("expired")
	}
	var b bytes.Buffer
	f := frame{Type: "vote", Peer: ^uint32(0)}
	if e := writeFrame(&b, f); e != nil {
		t.Fatal(e)
	}
	for i := 0; i < b.Len(); i++ {
		if _, e := readFrame(bytes.NewReader(b.Bytes()[:i])); e == nil {
			t.Fatal(i)
		}
	}
	for i := 0; i < 6; i++ {
		raw := bytes.Clone(b.Bytes())
		raw[i] ^= 128
		if _, e := readFrame(bytes.NewReader(raw)); e == nil {
			t.Fatal(i)
		}
	}
	if r, e := readFrame(&b); e != nil || r != f {
		t.Fatal("frame")
	}
}
func TestP02(t *testing.T) {
	tc, ca := identity(t)
	f, _, stop := server(t, tc, ca, false, 0)
	defer stop()
	f.Password = "only this room"
	f.Limit = 2
	h := open(t, f)
	defer h.Close()
	f.Invite = h.Invite
	bad := f
	bad.CA = ""
	reject(t, bad, nil)
	bad = f
	bad.Password = "wrong"
	reject(t, bad, ErrDenied)
	bad = f
	bad.Pin = "mismatch"
	reject(t, bad, ErrInvite)
	bad = f
	bad.App = "different"
	reject(t, bad, ErrInvite)
	v, _ := Parse(f.Invite)
	v.Token = randomToken()
	bad = f
	bad.Invite = v.FormatInvite()
	reject(t, bad, ErrDenied)
	g := open(t, f)
	defer g.Close()
	f.Password = ""
	f.Invite = ""
	h2 := open(t, f)
	defer h2.Close()
	f.Invite = h2.Invite
	var wg sync.WaitGroup
	guests := make(chan *Client, 8)
	for range 8 {
		wg.Go(func() {
			cl, e := Open(t.Context(), f)
			if e == nil {
				guests <- cl
			} else if e != ErrFull {
				t.Error(e)
			}
		})
	}
	wg.Wait()
	close(guests)
	if len(guests) != 1 {
		t.Fatalf("admitted %d guests", len(guests))
	}
	g2 := <-guests
	defer g2.Close()
	a, b := event(t, h, "tcp"), event(t, g, "tcp")
	x, y := event(t, h2, "tcp"), event(t, g2, "tcp")
	check(t, a, b, []byte("one"))
	check(t, y, x, []byte("two"))
	for _, c := range []net.Conn{b, y} {
		c.SetReadDeadline(time.Now().Add(25 * time.Millisecond))
		if n, e := c.Read(make([]byte, 16)); n != 0 || e == nil {
			t.Fatal("foreign bytes")
		}
	}
}
func TestL02(t *testing.T) {
	tc, ca := identity(t)
	f, _, stop := server(t, tc, ca, false, 0)
	defer stop()
	h := open(t, f)
	defer h.Close()
	f.Invite = h.Invite
	g := open(t, f)
	a, b := event(t, h, "tcp"), event(t, g, "tcp")
	check(t, a, b, []byte("first"))
	b.Write([]byte("stale"))
	b.Close()
	g.Close()
	g.Close()
	second := open(t, f)
	defer second.Close()
	if second.ID == g.ID {
		t.Fatal("ID reuse")
	}
	x, y := event(t, h, "tcp"), event(t, second, "tcp")
	check(t, y, x, []byte("fresh"))
	stop()
	x.SetReadDeadline(time.Now().Add(time.Second))
	if _, e := x.Read(make([]byte, 32)); e == nil {
		t.Fatal("broker loss not detected")
	}
	r, _, shutdown := server(t, tc, ca, false, 2*time.Second)
	defer shutdown()
	old, _ := Parse(f.Invite)
	old.Broker = r.Broker
	r.Invite = old.FormatInvite()
	reject(t, r, ErrDenied)
	r.Invite = ""
	host := open(t, r)
	defer host.Close()
	r.Invite = host.Invite
	guest := open(t, r)
	defer guest.Close()
	check(t, event(t, host, "tcp"), event(t, guest, "tcp"), []byte("restart"))
	time.Sleep(2200 * time.Millisecond)
	reject(t, r, ErrInvite)
}
func TestT01TCP(t *testing.T) {
	tc, ca := identity(t)
	f, s, stop := server(t, tc, ca, false, 0)
	defer stop()
	h := open(t, f)
	defer h.Close()
	f.Invite = h.Invite
	g := open(t, f)
	defer g.Close()
	a, b := event(t, h, "tcp"), event(t, g, "tcp")
	start := time.Now()
	const n = 16 << 20
	var wg sync.WaitGroup
	for i, link := range [][2]net.Conn{{a, b}, {b, a}} {
		src := make([]byte, n)
		for j := range src {
			src[j] = byte(j*223 + j/256 + i)
		}
		wg.Go(func() {
			link[0].SetWriteDeadline(time.Now().Add(45 * time.Second))
			for pos := 0; pos < n; {
				size := min(n-pos, 1+(pos*41+71)%65537)
				w, e := link[0].Write(src[pos : pos+size])
				if e != nil || w < 1 {
					t.Error("write", e)
					return
				}
				pos += w
			}
		})
		wg.Go(func() {
			link[1].SetReadDeadline(time.Now().Add(45 * time.Second))
			dst := make([]byte, n)
			for pos := 0; pos < n; {
				k, e := io.ReadFull(link[1], dst[pos:min(n, pos+1+(pos*11+23)%16384)])
				if e != nil {
					t.Error(e)
					return
				}
				pos += k
			}
			if !bytes.Equal(src, dst) {
				t.Error("mismatch")
			}
			t.Logf("direction=%d bytes=%d sha256=%x", i, n, sha256.Sum256(dst))
		})
	}
	wg.Wait()
	if s.Total.Load() != 2*n {
		t.Fatal("broker byte count", s.Total.Load())
	}
	t.Logf("elapsed=%v relay_bytes=%d", time.Since(start), s.Total.Load())
	check(t, a, b, []byte{1})
	check(t, b, a, []byte{2})
	t.Logf("ACK bytes forwarded after quota, elapsed=%v", time.Since(start))
}
