package transport

import (
	"context"

	"testing"
	"time"
)

func TestDirectory(t *testing.T) {
	tc, ca := identity(t)
	f, _, stop := server(t, tc, ca, true, time.Minute)
	defer stop()
	f.Mode = "auto"
	legacy := open(t, f)
	defer legacy.Close()
	legacyTicket, _ := Parse(legacy.Invite)
	short := f
	short.Short = legacyTicket.Code
	if _, e := Open(t.Context(), short); e == nil {
		t.Fatal("legacy room exposed")
	}
	f.Directory = &Listing{Title: "Parkbank", Game: 2, Rating: 1150, Region: "EU", Listed: true, Pin: f.Pin, Spectate: true}
	host := open(t, f)
	defer host.Close()
	inv, _ := Parse(host.Invite)
	if !validToken(host.Successor) {
		t.Fatal("no successor")
	}
	another := f
	another.Directory = &Listing{Title: "Dach", Game: 5, Rating: 1800, Listed: true, Pin: f.Pin}
	b := open(t, another)
	defer b.Close()
	private := f
	private.Directory = &Listing{Title: "hidden", Pin: f.Pin}
	private.Password = "private"
	hidden := open(t, private)
	defer hidden.Close()
	secret, _ := Parse(hidden.Invite)
	list, e := Browse(t.Context(), f, 1700, -1)
	if e != nil || len(list) != 2 || list[0].Title != "Dach" || list[1].Pin != "" || list[1].Code != inv.Code {
		t.Fatal("list", list, e)
	}
	list, e = Browse(t.Context(), f, 1700, 2)
	if e != nil || len(list) != 1 || list[0].Title != "Parkbank" {
		t.Fatal(list, e)
	}
	g := f
	g.Pin = ""
	g.Directory = nil
	g.Short = secret.Code
	g.RelayOnly = true
	if _, e := Open(t.Context(), g); e == nil {
		t.Fatal("missing password admitted")
	}
	g.Password = "private"
	p := open(t, g)
	defer p.Close()
	check(t, event(t, hidden, "relay"), event(t, p, "relay"), []byte("secret"))
	g.Password = ""
	g.Short = inv.Code
	a := open(t, g)
	check(t, event(t, host, "relay"), event(t, a, "relay"), []byte("protected"))
	if a.Successor != "" || !a.private {
		t.Fatal("room secret leaked")
	}
	join, _ := Parse(a.Invite)
	if join.Pin != f.Pin || join.Code != inv.Code {
		t.Fatal("guest pin")
	}
	a.Close()
	g.RelayOnly = false
	a = open(t, g)
	defer a.Close()
	check(t, event(t, host, "direct"), event(t, a, "direct"), []byte("direct"))
	host.Close()
	f.Reclaim = inv.Code
	f.Successor = randomToken()
	if _, e := Open(t.Context(), f); e == nil {
		t.Fatal("accepted fake successor")
	}
	f.Successor = host.Successor
	f.Directory.Pin = "newpin"
	f.Pin = "newpin"
	var next *Client
	for i := 0; i < 15; i++ {
		next, e = Open(t.Context(), f)
		if e == nil {
			break
		}
		time.Sleep(20 * time.Millisecond)
	}
	if e != nil {
		t.Fatal(e)
	}
	defer next.Close()
	if next.Successor == host.Successor {
		t.Fatal("key reuse")
	}
	g.RelayOnly = true
	rejoined := open(t, g)
	defer rejoined.Close()
	check(t, event(t, next, "relay"), event(t, rejoined, "relay"), []byte("migrated"))
	again, _ := Parse(rejoined.Invite)
	if again.Pin != "newpin" {
		t.Fatal("stale pin")
	}
	if _, e = Open(t.Context(), f); e == nil {
		t.Fatal("replayed key")
	}
}
func TestIPv6Directory(t *testing.T) {
	tc, ca := identity(t)
	l, u, e := ListenPair("tcp6", "[::1]:0")
	if e != nil {
		t.Fatal(e)
	}
	defer u.Close()
	ctx, cancel := context.WithCancel(t.Context())
	defer cancel()
	s := &Server{TLS: tc, UDP: u}
	done := make(chan error, 1)
	go func() { done <- s.Serve(ctx, l) }()
	defer func() {
		cancel()
		if err := <-done; err != nil {
			t.Error(err)
		}
	}()
	f := Config{Broker: l.Addr().String(), CA: ca, App: "ipv6", Pin: "test", Directory: &Listing{Title: "IPv6", Pin: "test", Listed: true}}
	h := open(t, f)
	defer h.Close()
	list, e := Browse(ctx, f, 1000, -1)
	if e != nil || len(list) != 1 {
		t.Fatal("v6", e)
	}
	f.Directory = nil
	f.Short = list[0].Code
	g := open(t, f)
	defer g.Close()
	check(t, event(t, h, "direct"), event(t, g, "direct"), []byte("v6"))
}

func TestConcurrentPassword(t *testing.T) {
	tc, ca := identity(t)
	f, s, stop := server(t, tc, ca, false, time.Minute)
	defer stop()
	f.Password = "test"
	h := open(t, f)
	defer h.Close()
	if cap(s.kdf) != 2 || cap(s.waiting) != 16 {
		t.Fatal("limits")
	}
	f.Invite = h.Invite
	start := make(chan struct{})
	done := make(chan error, 3)
	for i := 0; i < 3; i++ {
		go func() {
			<-start
			c, e := Open(t.Context(), f)
			if e == nil {
				c.Close()
			}
			done <- e
		}()
	}
	close(start)
	for i := 0; i < 3; i++ {
		if e := <-done; e != nil {
			t.Error(e)
		}
	}
}
