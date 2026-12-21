package transport

import (
	"bytes"
	"context"
	"io"
	"net"
	"testing"
	"time"
)

func TestP02Capacity(t *testing.T) {
	tc, ca := identity(t)
	f, s, stop := server(t, tc, ca, false, 0)
	defer stop()
	h := open(t, f)
	defer h.Close()
	f.Invite = h.Invite
	var blocked, fast, remote net.Conn
	for i := 1; i < 32; i++ {
		g := open(t, f)
		defer g.Close()
		a, b := event(t, h, "tcp"), event(t, g, "tcp")
		payload := []byte{byte(i), byte(i * i), 0}
		check(t, a, b, payload)
		check(t, b, a, payload)
		if i == 1 {
			blocked = a
		}
		if i == 31 {
			fast, remote = a, b
		}
	}
	reject(t, f, ErrFull)
	s.mu.Lock()
	members := len(s.rooms)
	active := len(s.active)
	s.mu.Unlock()
	if members != 1 || active != 94 {
		t.Fatalf("rooms %d, active %d", members, active)
	}
	done := make(chan error, 1)
	blocked.SetWriteDeadline(time.Now().Add(2 * time.Second))
	go func() { _, e := io.CopyN(blocked, bytes.NewReader(make([]byte, 24<<20)), 24<<20); done <- e }()
	time.Sleep(40 * time.Millisecond)
	start := time.Now()
	for range 10 {
		check(t, fast, remote, []byte("alive"))
	}
	t.Logf("32 members, 10 transfers while slow guest not reading in %v", time.Since(start))
	h.Drop(2)
	select {
	case <-done:
	case <-time.After(4 * time.Second):
		t.Fatal("blocked transfer did not terminate")
	}
	check(t, fast, remote, []byte("still alive"))
}
func TestL02AbortJoin(t *testing.T) {
	tc, ca := identity(t)
	f, _, stop := server(t, tc, ca, false, 0)
	defer stop()
	h := open(t, f)
	defer h.Close()
	f.Invite = h.Invite
	ctx, cancel := context.WithCancel(t.Context())
	cancel()
	if g, e := Open(ctx, f); e == nil {
		g.Close()
		t.Fatal("accepted after cancel")
	}
	g := open(t, f)
	defer g.Close()
	check(t, event(t, g, "tcp"), event(t, h, "tcp"), []byte("after cancel"))
}
