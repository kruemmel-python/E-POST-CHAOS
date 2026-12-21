package udp

import (
	"bytes"
	"context"
	"crypto/rand"
	"fmt"
	"io"
	prng "math/rand"
	"net"
	"net/netip"
	"sync/atomic"
	"testing"
	"time"
)

type sim struct {
	*net.UDPConn
	r                                         *prng.Rand
	ready, start                              time.Time
	loss                                      int
	broker                                    netip.AddrPort
	blocked                                   string
	direct, drops, delivered, dups, reordered atomic.Int64
}

func (s *sim) WriteToUDPAddrPort(b []byte, to netip.AddrPort) (int, error) {
	if to != s.broker {
		s.direct.Add(1)
	}
	if s.blocked == "all" || (to != s.broker && s.blocked == "direct") {
		return len(b), nil
	}
	if len(b) > maxPacket {
		panic("oversize UDP")
	}
	if s.loss == 0 {
		return s.UDPConn.WriteToUDPAddrPort(b, to)
	}
	now := time.Now()
	if now.After(s.ready) {
		s.ready = now
	}
	s.ready = s.ready.Add(time.Duration(len(b)) * 800 * time.Nanosecond)
	if s.r.Intn(100) < s.loss || s.loss == 10 && now.Sub(s.start) >= time.Second && now.Sub(s.start) < 4*time.Second {
		s.drops.Add(1)
		return len(b), nil
	}
	d := time.Until(s.ready) + time.Duration(25+s.r.Intn(31))*time.Millisecond
	if s.r.Intn(100) < 2 {
		d += 30 * time.Millisecond
		s.reordered.Add(1)
	}
	deliver := func() { s.UDPConn.WriteToUDPAddrPort(b, to); s.delivered.Add(1) }
	time.AfterFunc(d, deliver)
	if s.r.Intn(100) == 0 {
		time.AfterFunc(d+time.Millisecond, deliver)
		s.dups.Add(1)
	}
	return len(b), nil
}
func pair(t *testing.T, mode string, seed int64, loss int, blocked string, size int) {
	t.Helper()
	r, e := Listen("127.0.0.1:0")
	if e != nil {
		t.Fatal(e)
	}
	defer r.Close()
	key, h, g := [32]byte{}, [32]byte{}, [32]byte{}
	rand.Read(key[:])
	rand.Read(h[:])
	rand.Read(g[:])
	if e = r.Add(key, mode != "relay", h, g); e != nil {
		t.Fatal(e)
	}
	defer r.Remove(key)
	ctx, cancel := context.WithTimeout(context.Background(), 120*time.Second)
	defer cancel()
	var con [2]*Conn
	var links [2]*sim
	var err [2]error
	done := make(chan bool, 2)
	start := time.Now()
	for i, secret := range [][32]byte{h, g} {
		go func() {
			con[i], err[i] = connect(ctx, r.Addr().String(), key, i == 0, mode, secret, func(raw *net.UDPConn) socket {
				links[i] = &sim{UDPConn: raw, r: prng.New(prng.NewSource(seed + int64(i))), loss: loss, broker: r.Addr().(*net.UDPAddr).AddrPort(), blocked: blocked, start: start}
				return links[i]
			})
			done <- true
		}()
	}
	<-done
	<-done
	if blocked == "all" {
		if err[0] == nil || err[1] == nil || time.Since(start) > 2*time.Second {
			t.Fatal(err, time.Since(start))
		}
		return
	}
	expected := mode
	if mode == "auto" {
		expected = "direct"
		if blocked == "direct" {
			expected = "relay"
		}
	}
	for i, c := range con {
		if err[i] != nil {
			t.Fatal(i, err[i], r.Forwarded(), links[i].direct.Load(), links[i].broker)
		}
		defer c.Close()
		if c.Path() != expected || c.Stats().Decision > 2*time.Second {
			t.Fatal(c.Stats())
		}
		dl, _ := ctx.Deadline()
		c.SetDeadline(dl)
	}
	before := r.Forwarded()
	start = time.Now()
	completed := make(chan error, 4)
	for i, c := range con {
		data := make([]byte, size)
		prng.New(prng.NewSource(seed + int64(i))).Read(data)
		go func() {
			for p := 0; p < len(data); {
				n, e := c.Write(data[p:min(p+1+(p*13)%28001, len(data))])
				if e != nil {
					completed <- e
					return
				}
				p += n
			}
			completed <- nil
		}()
		go func() {
			buf := make([]byte, 933)
			for p := 0; p < len(data); {
				n, e := con[1-i].Read(buf)
				if e != nil {
					completed <- e
					return
				}
				if n == 0 || p+n > len(data) || !bytes.Equal(buf[:n], data[p:p+n]) {
					completed <- fmt.Errorf("byte mismatch %d", p)
					return
				}
				p += n
			}
			completed <- nil
		}()
	}
	for range 4 {
		if e := <-completed; e != nil {
			t.Fatal(e, con[0].Stats(), con[1].Stats())
		}
	}
	if expected == "relay" && r.Forwarded() == before || expected == "direct" && r.Forwarded() > before+10 {
		t.Fatal("relay count", before, r.Forwarded())
	}
	for i, c := range con {
		st := c.Stats()
		s := links[i]
		if mode == "relay" && s.direct.Load() != 0 || expected == "direct" && s.direct.Load() == 0 || st.HighWater > wnd {
			t.Fatal("policy or window", st)
		}
		t.Logf("side=%d seed=%d loss=%d bytes=%d duration=%v stats=%+v relay=%d direct=%d drops=%d duplicates=%d reordered=%d", i, seed, loss, size, time.Since(start), st, r.Forwarded(), s.direct.Load(), s.drops.Load(), s.dups.Load(), s.reordered.Load())
	}
	if e := con[0].CloseWrite(); e != nil {
		t.Fatal(e)
	}
	if _, e := con[1].Read(make([]byte, 1)); e != io.EOF {
		t.Fatal("missing EOF", e)
	}
	if loss == 0 {
		if e := con[0].SendDatagram([]byte("dgram")); e != nil {
			t.Fatal(e)
		}
		contextD, stop := context.WithTimeout(ctx, time.Second)
		defer stop()
		b, e := con[1].ReceiveDatagram(contextD)
		if e != nil || string(b) != "dgram" {
			t.Fatal(e, string(b))
		}
	}
}
func TestT01(t *testing.T) {
	for _, m := range []string{"direct", "relay"} {
		t.Run(m, func(t *testing.T) { pair(t, m, 4, 0, "", 16<<20) })
	}
}
func TestT02(t *testing.T) {
	for _, m := range []string{"direct", "relay"} {
		for _, seed := range []int64{4, 42, 2026} {
			t.Run(fmt.Sprint(m, seed), func(t *testing.T) { t.Parallel(); pair(t, m, seed, 3, "", 1<<20) })
		}
		t.Run(m+"Stress", func(t *testing.T) { t.Parallel(); pair(t, m, 42, 10, "", 1<<20) })
	}
}
func TestT03(t *testing.T) { pair(t, "auto", 1, 0, "direct", 1<<14); pair(t, "auto", 1, 0, "all", 1) }
func TestP01(t *testing.T) {
	c := makeCodec([32]byte{1}, "guest")
	p := c.pack(segment, []byte("valid"))
	for i := range p {
		if a, _ := c.unpack(p[:i]); a != 0 {
			t.Fatal(i)
		}
	}
	bad := bytes.Clone(p)
	bad[18] ^= 55
	if a, _ := c.unpack(bad); a != 0 {
		t.Fatal("unauthenticated")
	}
	if a, _ := c.unpack(p); a != segment {
		t.Fatal("valid rejected")
	}
	if a, _ := c.unpack(p); a != 0 {
		t.Fatal("duplicate")
	}
	c.count = 1 << 31
	if c.pack(segment, nil) != nil {
		t.Fatal("sequence limit")
	}
}
