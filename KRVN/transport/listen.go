package transport

import (
	"krvn/udp"
	"math/rand/v2"
	"net"
	"strconv"
)

// Windows can reserve contiguous blocks of UDP ports independently of TCP.
// On a dynamic request try the OS default, then sample the dynamic range
// independently instead of walking the same excluded block sequentially.
func ListenPair(network, address string) (net.Listener, *udp.Relay, error) {
	host, port, _ := net.SplitHostPort(address)
	for i := 0; ; i++ {
		if i > 0 {
			address = net.JoinHostPort(host, strconv.Itoa(49152+rand.IntN(16384)))
		}
		l, e := net.Listen(network, address)
		if e == nil {
			var relay *udp.Relay
			relay, e = udp.Listen(l.Addr().String())
			if e == nil {
				return l, relay, nil
			}
			l.Close()
		}
		if port != "0" || i >= 31 {
			return nil, nil, e
		}
	}
}
