package transport

import (
	"encoding/binary"
	"io"
	"krvn/udp"
	"sort"
	"testing"
	"time"
)

func TestLocalMetrics(t *testing.T) {
	tc, ca := identity(t)
	for _, path := range []string{"tcp", "direct", "relay"} {
		t.Run(path, func(t *testing.T) {
			cfg, s, stop := server(t, tc, ca, true, 0)
			defer stop()
			cfg.Mode = path
			host := open(t, cfg)
			defer host.Close()
			cfg.Invite = host.Invite
			start := time.Now()
			guest := open(t, cfg)
			defer guest.Close()
			a, b := event(t, host, path), event(t, guest, path)
			setup := time.Since(start)
			deadline := time.Now().Add(15 * time.Second)
			a.SetDeadline(deadline)
			b.SetDeadline(deadline)
			var frame, recv [32]byte
			samples := make([]int64, 100)
			var jitter int64
			for i := range samples {
				binary.BigEndian.PutUint32(frame[:4], uint32(i))
				before := time.Now()
				for step := 0; step < 2; step++ {
					if n, e := a.Write(frame[:]); n != len(frame) || e != nil {
						t.Fatal(n, e)
					}
					if _, e := io.ReadFull(b, recv[:]); e != nil || recv != frame {
						t.Fatal("payload", e)
					}
					a, b = b, a
				}
				samples[i] = time.Since(before).Microseconds()
				if i > 0 {
					delta := samples[i] - samples[i-1]
					jitter += max(delta, -delta)
				}
			}
			sort.Slice(samples, func(i, j int) bool { return samples[i] < samples[j] })
			t.Logf("path=%s join_us=%d n=100 rtt50_us=%d rtt95_us=%d mean_abs_delta_us=%d tcp_relay_bytes=%d", path, setup.Microseconds(), samples[49], samples[94], jitter/99, s.Total.Load())
			if u, ok := a.(*udp.Conn); ok {
				t.Logf("host=%+v", u.Stats())
			}
		})
	}
}
