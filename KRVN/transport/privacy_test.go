package transport

import (
	"krvn/udp"
	"net"
	"testing"
	"time"
)

func TestD01(t *testing.T) {
	tc, ca := identity(t)
	for _, policy := range []string{"host", "guest", "both", "mixed"} {
		t.Run(policy, func(t *testing.T) {
			f, s, stop := server(t, tc, ca, true, 0)
			defer stop()
			f.Mode = "auto"
			f.RelayOnly = policy == "host" || policy == "both"
			h := open(t, f)
			defer h.Close()
			f.Invite = h.Invite
			f.RelayOnly = false
			var x, y net.Conn
			if policy == "mixed" {
				g := open(t, f)
				defer g.Close()
				x, y = event(t, h, "direct"), event(t, g, "direct")
				check(t, x, y, []byte("direct"))
			}
			f.RelayOnly = policy != "host"
			for i := range 2 {
				g := open(t, f)
				defer g.Close()
				a, b := event(t, h, "relay"), event(t, g, "relay")
				check(t, a, b, []byte{byte(i), 1})
				check(t, b, a, []byte{byte(i), 2})
				if x != nil {
					check(t, x, y, []byte("still direct"))
				}
				for _, side := range []net.Conn{a, b} {
					st := side.(*udp.Conn).Stats()
					if st.CandidateBytes != 0 || st.DirectPackets != 0 || side.RemoteAddr().String() != s.UDP.Addr().String() {
						t.Fatal(st)
					}
					t.Logf("join=%d path=%s candidateBytes=%d directPackets=%d confirmedPayload=%d", i, st.Path, st.CandidateBytes, st.DirectPackets, st.ReceivedBytes)
				}
				g.Close()
				a.SetReadDeadline(time.Now().Add(4 * time.Second))
				if _, err := a.Read(make([]byte, 1)); err == nil {
					t.Fatal("unexpected data after leave")
				} else if ne, ok := err.(net.Error); ok && ne.Timeout() {
					t.Fatal("leave timeout")
				}
			}
		})
	}
}
func TestT03Blackhole(t *testing.T) {
	tc, ca := identity(t)
	f, _, stop := server(t, tc, ca, true, 0)
	defer stop()
	sink, e := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1)})
	if e != nil {
		t.Fatal(e)
	}
	defer sink.Close()
	f.Mode = "auto"
	f.UDPPort = sink.LocalAddr().(*net.UDPAddr).Port
	h := open(t, f)
	defer h.Close()
	f.Invite = h.Invite
	start := time.Now()
	g := open(t, f)
	defer g.Close()
	check(t, event(t, h, "tcp"), event(t, g, "tcp"), []byte("fallback"))
	t.Log("guest join including TCP/TLS and data", time.Since(start))
	g.Close()
	h.Close()
	stop()
	start = time.Now()
	if c, e := Open(t.Context(), f); e == nil {
		c.Close()
		t.Fatal("unexpected success")
	} else {
		t.Log("broker offline", time.Since(start))
	}
}
