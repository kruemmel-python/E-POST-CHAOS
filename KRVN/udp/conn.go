package udp

import (
	"context"
	"errors"
	"io"
	"net"
	"net/netip"
	"os"
	"sync"
	"time"
)

const (
	wnd = 256
	mtu = maxBody - 8
)

type Stats struct {
	CandidateBytes, DirectPackets                                           uint64
	Path                                                                    string
	RTT, Jitter, Decision                                                   time.Duration
	Sent, Received, Retransmissions, DirectProbes, SentBytes, ReceivedBytes uint64
	HighWater                                                               int
}
type frame struct {
	b     []byte
	sent  time.Time
	tries int
}
type socket interface {
	LocalAddr() net.Addr
	SetReadDeadline(time.Time) error
	ReadFromUDPAddrPort([]byte) (int, netip.AddrPort, error)
	WriteToUDPAddrPort([]byte, netip.AddrPort) (int, error)
	Close() error
}
type Conn struct {
	closing, finAck bool
	refresh         time.Time
	newestReady     uint64
	finishTime      time.Time
	sync.Mutex
	socket                                   socket
	broker, remote                           netip.AddrPort
	up, down, tx, rx                         *codec
	stats                                    Stats
	read, write                              time.Time
	send                                     map[uint64]*frame
	receive                                  map[uint64][]byte
	next, base, credit, offset, final        uint64
	in                                       []byte
	done, changed, wake                      chan struct{}
	dg                                       chan []byte
	closed                                   error
	last, lastRx, lastAck, backoff, nextSend time.Time
	cwnd                                     float64
	early                                    bool
}

func (c *Conn) Stats() Stats        { c.Lock(); defer c.Unlock(); return c.stats }
func (c *Conn) Path() string        { return c.stats.Path }
func (c *Conn) LocalAddr() net.Addr { return c.socket.LocalAddr() }
func (c *Conn) RemoteAddr() net.Addr {
	c.Lock()
	defer c.Unlock()
	return net.UDPAddrFromAddrPort(c.remote)
}
func (c *Conn) signal() { close(c.changed); c.changed = make(chan struct{}) }
func (c *Conn) kick() {
	select {
	case c.wake <- struct{}{}:
	default:
	}
}
func (c *Conn) stop(e error) {
	if c.closed != nil {
		return
	}
	c.closed = e
	close(c.done)
	c.signal()
	c.socket.Close()
}

// CloseWrite waits until the receiver confirms every segment and the
// final stream position. Close remains an immediate cancellation.
func (c *Conn) CloseWrite() error {
	c.Lock()
	defer c.Unlock()
	if !c.closing {
		c.closing = true
		c.signal()
		c.kick()
	}
	for !c.finAck {
		if c.closed != nil {
			return c.closed
		}
		if e := c.wait(c.write); e != nil {
			return e
		}
	}
	return nil
}
func (c *Conn) Close() error {
	c.Lock()
	defer c.Unlock()
	if c.closed == nil {
		for i := 0; i < 3; i++ {
			c.emit(finish, be.AppendUint64(nil, c.next))
		}
		c.stop(net.ErrClosed)
	}
	return nil
}
func (c *Conn) SetDeadline(t time.Time) error {
	c.Lock()
	defer c.Unlock()
	c.read = t
	c.write = t
	c.signal()
	return nil
}
func (c *Conn) SetReadDeadline(t time.Time) error {
	c.Lock()
	defer c.Unlock()
	c.read = t
	c.signal()
	return nil
}
func (c *Conn) SetWriteDeadline(t time.Time) error {
	c.Lock()
	defer c.Unlock()
	c.write = t
	c.signal()
	return nil
}
func (c *Conn) wait(t time.Time) error {
	ch := c.changed
	c.Unlock()
	defer c.Lock()
	if t.IsZero() {
		<-ch
		return nil
	}
	select {
	case <-ch:
		return nil
	case <-time.After(time.Until(t)):
		return os.ErrDeadlineExceeded
	}
}
func (c *Conn) Read(b []byte) (int, error) {
	c.Lock()
	defer c.Unlock()
	for {
		if len(c.in) > 0 {
			n := copy(b, c.in)
			c.in = c.in[n:]
			return n, nil
		}
		if c.final == c.offset {
			return 0, io.EOF
		}
		if block, ok := c.receive[c.offset]; ok {
			delete(c.receive, c.offset)
			c.offset++
			c.in = block
			continue
		}
		if c.closed != nil {
			return 0, c.closed
		}
		if e := c.wait(c.read); e != nil {
			return 0, e
		}
	}
}
func (c *Conn) Write(p []byte) (int, error) {
	c.Lock()
	defer c.Unlock()
	n := 0
	for len(p) > 0 {
		if c.closed != nil {
			return n, c.closed
		}
		if c.closing {
			return n, net.ErrClosed
		}
		if c.next >= 1<<60 {
			return n, errInvalid
		}
		if c.next-c.base >= wnd {
			if e := c.wait(c.write); e != nil {
				return n, e
			}
			continue
		}
		size := min(mtu, len(p))
		if len(c.send) == 0 {
			c.lastAck = time.Now()
		}
		c.send[c.next] = &frame{b: be.AppendUint64(nil, c.next)}
		c.send[c.next].b = append(c.send[c.next].b, p[:size]...)
		c.next++
		c.stats.HighWater = max(c.stats.HighWater, len(c.send))
		n += size
		p = p[size:]
		c.kick()
	}
	return n, nil
}
func (c *Conn) SendDatagram(b []byte) error {
	c.Lock()
	defer c.Unlock()
	if len(b) > maxBody {
		return errInvalid
	}
	if c.closed != nil {
		return c.closed
	}
	return c.emit(message, b)
}
func (c *Conn) ReceiveDatagram(ctx context.Context) ([]byte, error) {
	select {
	case <-c.done:
		return nil, net.ErrClosed
	case <-ctx.Done():
		return nil, ctx.Err()
	case b := <-c.dg:
		return b, nil
	}
}
func (c *Conn) emit(t byte, b []byte) error {
	data := c.tx.pack(t, b)
	if data == nil {
		return errInvalid
	}
	_, e := c.socket.WriteToUDPAddrPort(data, c.remote)
	if e == nil {
		c.last = time.Now()
		c.stats.Sent++
		if c.remote != c.broker {
			c.stats.DirectPackets++
		}
		c.stats.SentBytes += uint64(len(data))
	}
	return e
}
func (c *Conn) sample(d time.Duration) {
	if c.stats.RTT == 0 {
		c.stats.RTT = d
		c.stats.Jitter = d / 2
		return
	}
	c.stats.Jitter = (3*c.stats.Jitter + (c.stats.RTT - d).Abs()) / 4
	c.stats.RTT = (7*c.stats.RTT + d) / 8
}
func (c *Conn) handle(t byte, p []byte) {
	if t == 0 {
		return
	}
	now := time.Now()
	c.lastRx = now
	c.stats.Received++
	c.stats.ReceivedBytes += uint64(len(p) + overhead)
	switch t {
	case message:
		select {
		case c.dg <- p:
		default:
		}
		return
	case directProbe:
		if c.Path() == "direct" {
			c.emit(directOK, p)
		}
		return
	case relayProbe:
		if c.Path() == "relay" {
			c.emit(relayOK, p)
		}
		return
	case ping:
		if len(p) == 8 {
			c.emit(pong, p)
		}
		return
	case pong:
		return
	}
	if len(p) < 8 {
		return
	}
	n := be.Uint64(p)
	switch t {
	case segment:
		if len(p) == 8 || n >= c.offset+wnd || n >= c.final {
			return
		}
		if n >= c.offset {
			if _, ok := c.receive[n]; !ok {
				c.receive[n] = p[8:]
				c.signal()
			}
		}
		c.emit(receipt, be.AppendUint64(p[:8:8], c.offset))
	case receipt:
		if len(p) != 16 {
			return
		}
		credit := be.Uint64(p[8:])
		if credit > c.next {
			return
		}
		if credit > c.credit {
			c.credit = credit
		}
		f := c.send[n]
		if f == nil || f.tries == 0 {
			return
		}
		if f.tries == 1 {
			c.sample(now.Sub(f.sent))
		}
		if c.early {
			c.cwnd++
		} else {
			c.cwnd += 1 / c.cwnd
		}
		c.cwnd = min(c.cwnd, wnd)
		delete(c.send, n)
		c.lastAck = now
		for c.base < c.next && c.send[c.base] == nil {
			c.base++
		}
		c.signal()
		c.kick()
	case finished:
		if len(p) == 8 && c.closing && n == c.next && len(c.send) == 0 {
			c.finAck = true
			c.signal()
		}
	case finish:
		if len(p) == 8 && n >= c.offset && n <= c.offset+wnd {
			c.final = n
			c.emit(finished, p)
			c.signal()
		}
	}
}
func (c *Conn) reader() {
	var buf [65536]byte
	for {
		n, a, e := c.socket.ReadFromUDPAddrPort(buf[:])
		if e != nil {
			c.Lock()
			c.stop(e)
			c.Unlock()
			return
		}
		if n < overhead || n > maxPacket {
			continue
		}
		c.Lock()
		if a == c.broker {
			t, b := c.down.unpack(buf[:n])
			switch t {
			case challenge:
				if len(b) == 32 {
					c.socket.WriteToUDPAddrPort(c.up.pack(proof, b), c.broker)
				}
			case ready:
				if c.stats.Path == "direct" && c.down.rx[ready].top > c.newestReady && be.Uint64(buf[17:25]) == c.down.rx[ready].top {
					c.newestReady = c.down.rx[ready].top
					var candidate netip.AddrPort
					if candidate.UnmarshalBinary(b) == nil && candidate.IsValid() && candidate.Port() != 0 && !candidate.Addr().IsMulticast() && !candidate.Addr().IsUnspecified() && candidate.Addr().BitLen() == c.broker.Addr().BitLen() {
						c.remote = candidate
						c.emit(ping, make([]byte, 8))
					}
				}
			default:
				if c.remote == c.broker {
					c.handle(t, b)
				}
			}
		} else if a == c.remote {
			c.handle(c.rx.unpack(buf[:n]))
		}
		c.Unlock()
	}
}
func (c *Conn) sender() {
	timer := time.NewTicker(2 * time.Millisecond)
	defer timer.Stop()
	for {
		select {
		case <-timer.C:
		case <-c.done:
			return
		case <-c.wake:
		}
		c.Lock()
		c.flush(time.Now())
		c.Unlock()
	}
}
func (c *Conn) flush(now time.Time) {
	if c.closed != nil {
		return
	}
	if now.Sub(c.lastRx) > 40*time.Second || len(c.send) > 0 && now.Sub(c.lastAck) > 20*time.Second {
		c.stop(os.ErrDeadlineExceeded)
		return
	}
	// Revalidate the external mapping on silence or unacknowledged writes.
	if (now.Sub(c.lastRx) > 5*time.Second || len(c.send) > 0 && now.Sub(c.lastAck) > time.Second) && now.After(c.refresh) {
		c.refresh = now.Add(time.Second)
		c.socket.WriteToUDPAddrPort(c.up.pack(hello, make([]byte, maxBody)), c.broker)
		if c.remote == c.broker {
			c.emit(ping, make([]byte, 8))
		}
	}
	if now.Sub(c.last) > 15*time.Second {
		c.emit(ping, make([]byte, 8))
	}
	if c.closing && !c.finAck && len(c.send) == 0 && now.Sub(c.finishTime) > max(100*time.Millisecond, 2*c.stats.RTT) {
		c.finishTime = now
		c.emit(finish, be.AppendUint64(nil, c.next))
	}
	if len(c.send) == 0 || now.Before(c.nextSend) {
		return
	}
	timeout := max(45*time.Millisecond, min(2*time.Second, c.stats.RTT+5*c.stats.Jitter))
	if c.stats.RTT == 0 {
		timeout = 250 * time.Millisecond
	}
	flight, burst := 0, 0
	for i := c.base; i < c.next; i++ {
		f := c.send[i]
		if f == nil {
			continue
		}
		if f.tries > 0 {
			flight++
			if now.Sub(f.sent) < timeout {
				continue
			}
			c.stats.Retransmissions++
			if now.After(c.backoff) {
				c.cwnd = max(6, c.cwnd*.8)
				c.early = false
				c.backoff = now.Add(timeout)
			}
		} else {
			if flight >= int(c.cwnd) {
				continue
			}
			flight++
		}
		if f.tries == 0 && len(c.send) == 1 {
			c.lastAck = now
		}
		f.sent = now
		f.tries++
		burst++
		if e := c.emit(segment, f.b); e != nil {
			c.stop(e)
			return
		}
		if burst >= 24 {
			break
		}
	}
	if burst > 0 {
		c.nextSend = now.Add(time.Duration(float64(c.stats.RTT)*float64(burst)/c.cwnd) / 2)
	}
}

func Connect(ctx context.Context, address string, key [32]byte, host bool, mode string, secret [32]byte) (*Conn, error) {
	return connect(ctx, address, key, host, mode, secret, func(s *net.UDPConn) socket { return s })
}
func connect(ctx context.Context, address string, key [32]byte, host bool, mode string, secret [32]byte, wrap func(*net.UDPConn) socket) (*Conn, error) {
	if key == [32]byte{} || secret == [32]byte{} || secret == key || mode != "auto" && mode != "direct" && mode != "relay" {
		return nil, errInvalid
	}
	var d net.Dialer
	temp, e := d.DialContext(ctx, "udp", address)
	if e != nil {
		return nil, e
	}
	broker := temp.RemoteAddr().(*net.UDPAddr).AddrPort()
	temp.Close()
	network := "udp4"
	if broker.Addr().Is6() {
		network = "udp6"
	}
	raw, e := net.ListenUDP(network, nil)
	if e != nil {
		return nil, e
	}
	s := wrap(raw)
	success := false
	defer func() {
		if !success {
			s.Close()
		}
	}()
	c := &Conn{socket: s, broker: broker, up: makeCodec(secret, "up"), down: makeCodec(secret, "down"), tx: makeCodec(key, "host"), rx: makeCodec(key, "guest"), changed: make(chan struct{}), wake: make(chan struct{}, 1), done: make(chan struct{}), dg: make(chan []byte, 32), send: make(map[uint64]*frame), receive: make(map[uint64][]byte), final: ^uint64(0), cwnd: 16, early: true}
	if !host {
		c.tx, c.rx = c.rx, c.tx
	}
	start := time.Now()
	limit := start.Add(1870 * time.Millisecond)
	next := start
	var direct netip.AddrPort
	var token []byte
	var relayRTT time.Duration
	var buf [65536]byte
	known := false
	choose := func(isDirect bool, rtt time.Duration) (*Conn, error) {
		c.stats.Decision = time.Since(start)
		c.newestReady = c.down.rx[ready].top
		if isDirect {
			c.stats.Path = "direct"
			c.remote = direct
		} else {
			c.stats.Path = "relay"
			c.remote = broker
			c.tx = c.up
			c.rx = c.down
		}
		c.sample(rtt)
		s.SetReadDeadline(time.Time{})
		c.last = time.Now()
		c.lastRx = c.last
		c.lastAck = c.last
		success = true
		go c.sender()
		go c.reader()
		return c, nil
	}
	for time.Now().Before(limit) {
		if ctx.Err() != nil {
			return nil, ctx.Err()
		}
		if !time.Now().Before(next) {
			next = time.Now().Add(100 * time.Millisecond)
			if !known {
				if token == nil {
					s.WriteToUDPAddrPort(c.up.pack(hello, make([]byte, maxBody)), broker)
				} else {
					s.WriteToUDPAddrPort(c.up.pack(proof, token), broker)
				}
			} else {
				stamp := make([]byte, maxBody)
				be.PutUint64(stamp, uint64(time.Since(start)))
				if mode != "direct" {
					s.WriteToUDPAddrPort(c.up.pack(relayProbe, stamp), broker)
				}
				if direct.IsValid() && mode != "relay" && c.stats.DirectProbes < 20 {
					s.WriteToUDPAddrPort(c.tx.pack(directProbe, stamp), direct)
					c.stats.DirectProbes++
					c.stats.DirectPackets++
				}
			}
		}
		until := next
		if until.After(limit) {
			until = limit
		}
		s.SetReadDeadline(until)
		n, a, err := s.ReadFromUDPAddrPort(buf[:])
		if err != nil {
			if errors.Is(err, os.ErrDeadlineExceeded) {
				continue
			}
			return nil, err
		}
		if n > maxPacket {
			continue
		}
		if a == broker {
			t, b := c.down.unpack(buf[:n])
			switch t {
			case challenge:
				if len(b) == 32 {
					token = b
					next = time.Now()
				}
			case ready:
				c.stats.CandidateBytes += uint64(len(b))
				if known {
					continue
				}
				known = true
				next = time.Now()
				if len(b) > 0 && mode != "relay" {
					var candidate netip.AddrPort
					if candidate.UnmarshalBinary(b) == nil && candidate.IsValid() && !candidate.Addr().IsMulticast() && !candidate.Addr().IsUnspecified() && candidate.Port() != 0 {
						direct = candidate
					}
				}
			case relayProbe:
				if len(b) == maxBody && mode != "direct" {
					s.WriteToUDPAddrPort(c.up.pack(relayOK, b), broker)
				}
			case relayOK:
				if known && len(b) == maxBody && mode != "direct" {
					delta := time.Since(start)
					if be.Uint64(b) > uint64(delta) {
						continue
					}
					relayRTT = max(time.Nanosecond, delta-time.Duration(be.Uint64(b)))
					if relayRTT > 0 && (!direct.IsValid() || mode == "relay") {
						return choose(false, relayRTT)
					}
				}
			}
		} else if direct.IsValid() && a == direct {
			t, b := c.rx.unpack(buf[:n])
			if len(b) != maxBody {
				continue
			}
			if t == directProbe {
				s.WriteToUDPAddrPort(c.tx.pack(directOK, b), direct)
				c.stats.DirectPackets++
			}
			if t == directOK {
				rtt := time.Since(start) - time.Duration(be.Uint64(b))
				if rtt >= 0 && rtt <= time.Since(start) {
					return choose(true, max(time.Nanosecond, rtt))
				}
			}
		}
	}
	if relayRTT > 0 && mode == "auto" {
		return choose(false, relayRTT)
	}
	return nil, os.ErrDeadlineExceeded
}
