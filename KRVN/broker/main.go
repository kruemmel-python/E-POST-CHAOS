// Standalone TLS broker. No game code or dependency on SDL.
package main

import (
	"context"
	"crypto/tls"
	"flag"
	"fmt"
	"krvn/transport"
	"krvn/udp"
	"net"
	"os"
	"os/signal"
	"syscall"
	"time"
)

func run() error {
	addr := flag.String("listen", ":47935", "TCP interface:port")
	udpAddr := flag.String("udp", "", "UDP interface:port (default same as TCP, off disables UDP)")
	cert := flag.String("cert", "", "TLS certificate chain PEM")
	key := flag.String("key", "", "TLS private key PEM")
	limit := flag.Int("limit", 32, "maximum participants per room incl. host")
	ttl := flag.Duration("ttl", 2*time.Hour, "room lifetime (up to 24h)")
	flag.Parse()
	if *limit < 2 || *limit > 32 || *ttl < time.Second || *ttl > 24*time.Hour || flag.NArg() != 0 {
		return transport.ErrProtocol
	}
	pair, e := tls.LoadX509KeyPair(*cert, *key)
	if e != nil {
		return e
	}
	s := &transport.Server{TLS: &tls.Config{Certificates: []tls.Certificate{pair}}, TTL: *ttl, Limit: *limit}
	var l net.Listener
	if *udpAddr == "" {
		l, s.UDP, e = transport.ListenPair("tcp", *addr)
	} else {
		l, e = net.Listen("tcp", *addr)
		if e == nil && *udpAddr != "off" {
			s.UDP, e = udp.Listen(*udpAddr)
		}
	}
	if l != nil {
		defer l.Close()
	}
	if e != nil {
		return e
	}
	if s.UDP != nil {
		defer s.UDP.Close()
		*udpAddr = s.UDP.Addr().String()
	}
	ctx, cancel := signal.NotifyContext(context.Background(), os.Interrupt, syscall.SIGTERM)
	defer cancel()
	fmt.Printf("READY tcp=%s udp=%s\n", l.Addr(), *udpAddr)
	e = s.Serve(ctx, l)
	fmt.Printf("STOP tcp_bytes=%d\n", s.Total.Load())
	return e
}
func main() {
	if e := run(); e != nil {
		fmt.Fprintln(os.Stderr, "KRVN broker:", e)
		os.Exit(1)
	}
}
