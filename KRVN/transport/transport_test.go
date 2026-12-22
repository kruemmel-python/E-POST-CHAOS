package transport

import (
	"bytes"
	"context"
	"crypto/ed25519"
	"crypto/rand"
	"crypto/tls"
	"crypto/x509"
	"encoding/pem"
	"fmt"
	"io"

	"math/big"
	"net"
	"os"
	"runtime"
	"sync"
	"testing"
	"time"
)

func identity(t *testing.T) (*tls.Config, string) {
	t.Helper()
	pub, key, e := ed25519.GenerateKey(rand.Reader)
	if e != nil {
		t.Fatal(e)
	}
	tmpl := &x509.Certificate{SerialNumber: big.NewInt(15), NotBefore: time.Now().Add(-time.Minute), NotAfter: time.Now().Add(2 * time.Hour), IPAddresses: []net.IP{net.IPv4(127, 0, 0, 1), net.IPv6loopback}, KeyUsage: x509.KeyUsageDigitalSignature}
	der, e := x509.CreateCertificate(rand.Reader, tmpl, tmpl, pub, key)
	if e != nil {
		t.Fatal(e)
	}
	file := t.TempDir() + "/test.pem"
	if e = os.WriteFile(file, pem.EncodeToMemory(&pem.Block{Type: "CERTIFICATE", Bytes: der}), 0600); e != nil {
		t.Fatal(e)
	}
	return &tls.Config{Certificates: []tls.Certificate{{Certificate: [][]byte{der}, PrivateKey: key}}}, file
}
func server(t *testing.T, tc *tls.Config, ca string, useUDP bool, ttl time.Duration) (Config, *Server, func()) {
	t.Helper()
	var l net.Listener
	var e error
	s := &Server{TLS: tc, TTL: ttl}
	if useUDP {
		l, s.UDP, e = ListenPair("tcp4", "127.0.0.1:0")
	} else {
		l, e = net.Listen("tcp4", "127.0.0.1:0")
	}
	if e != nil {
		t.Fatal(e)
	}
	ctx, stop := context.WithCancel(t.Context())
	done := make(chan error, 1)
	go func() { done <- s.Serve(ctx, l) }()
	once := sync.Once{}
	closeAll := func() {
		once.Do(func() {
			stop()
			select {
			case err := <-done:
				if err != nil {
					t.Error(err)
				}
			case <-time.After(5 * time.Second):
				t.Fatal("server shutdown timeout")
			}
			if s.UDP != nil {
				s.UDP.Close()
			}
			if len(s.active)+len(s.rooms)+len(s.tickets) != 0 {
				t.Fatal("leaked server state")
			}
		})
	}
	return Config{CA: ca, Broker: l.Addr().String(), Mode: "tcp", App: "test", Pin: "hostpin"}, s, closeAll
}
func open(t *testing.T, f Config) *Client {
	t.Helper()
	c, e := Open(t.Context(), f)
	if e != nil {
		t.Fatal(e)
	}
	return c
}
func event(t *testing.T, c *Client, path string) net.Conn {
	t.Helper()
	select {
	case ev, ok := <-c.Events:
		if !ok || ev.Err != nil || ev.Path != path || ev.Conn == nil {
			t.Fatalf("expected %s got %s err %v", path, ev.Path, ev.Err)
		}
		return ev.Conn
	case <-time.After(12 * time.Second):
		t.Fatal("event timeout")
	}
	return nil
}
func check(t *testing.T, a, b net.Conn, p []byte) {
	t.Helper()
	buf := make([]byte, len(p))
	a.SetWriteDeadline(time.Now().Add(5 * time.Second))
	b.SetReadDeadline(time.Now().Add(5 * time.Second))
	if _, e := a.Write(p); e != nil {
		t.Fatal(e)
	}
	if _, e := io.ReadFull(b, buf); e != nil || !bytes.Equal(p, buf) {
		t.Fatal("payload", e)
	}
}
func TestL01(t *testing.T) {
	if os.Getenv("KRVN_L01") != "yes" {
		t.Skip("set KRVN_L01=yes to run five-minute endurance test")
	}
	tc, ca := identity(t)
	start := time.Now()
	sample := func(stage string, n int, s *Server) {
		var mem runtime.MemStats
		runtime.ReadMemStats(&mem)
		s.mu.Lock()
		defer s.mu.Unlock()
		fmt.Printf("{\"stage\":%q,\"seconds\":%.3f,\"step\":%d,\"pid\":%d,\"go\":%d,\"heap\":%d,\"sys\":%d,\"rooms\":%d,\"active\":%d,\"tickets\":%d,\"traffic\":%d}\n", stage, time.Since(start).Seconds(), n, os.Getpid(), runtime.NumGoroutine(), mem.HeapAlloc, mem.Sys, len(s.rooms), len(s.active), len(s.tickets), s.Total.Load())
	}
	for n := 1; n <= 100; n++ {
		f, s, stop := server(t, tc, ca, false, 0)
		h := open(t, f)
		f.Invite = h.Invite
		g := open(t, f)
		a, b := event(t, h, "tcp"), event(t, g, "tcp")
		check(t, a, b, []byte{byte(n)})
		check(t, b, a, []byte{byte(n)})
		g.Close()
		h.Close()
		stop()
		sample("cycle", n, s)
	}
	f, s, stop := server(t, tc, ca, false, 0)
	defer stop()
	h := open(t, f)
	f.Invite = h.Invite
	var guests []*Client
	var conns [][2]net.Conn
	for i := 0; i < 4; i++ {
		g := open(t, f)
		guests = append(guests, g)
		conns = append(conns, [2]net.Conn{event(t, h, "tcp"), event(t, g, "tcp")})
	}
	fmt.Println("BROKER", f.Broker)
	ticker := time.NewTicker(250 * time.Millisecond)
	defer ticker.Stop()
	load := time.Now()
	for n := 0; time.Since(load) < 5*time.Minute; n++ {
		for j, ab := range conns {
			p := bytes.Repeat([]byte{byte(n >> 8), byte(n), byte(j), 0}, 256)
			check(t, ab[0], ab[1], p)
			p[3] = 1
			check(t, ab[1], ab[0], p)
		}
		if n%120 == 0 {
			sample("load", n, s)
		}
		<-ticker.C
	}
	for _, g := range guests {
		g.Close()
	}
	h.Close()
	stop()
	sample("done", 100, s)
}
