package main

/*
#include "krvn.h"
int32_t krvn_fields_v1(uint32_t,uint32_t,uint32_t,uint32_t);
int32_t krvn_transition_v1(int32_t,int32_t);
*/
import "C"
import (
	"bytes"
	"context"
	"krvn/transport"
	"net"
	"strconv"
	"strings"
	"sync"
	"time"
	"unsafe"
)

type datagrams interface {
	SendDatagram([]byte) error
	ReceiveDatagram(context.Context) ([]byte, error)
}
type peer struct {
	conn             net.Conn
	path             string
	rtt              time.Duration
	up, down, tx, rx chan []byte
	rest             []byte
	active, closed   bool
	cancel           context.CancelFunc
}
type session struct {
	listing             *transport.Listing
	rooms               []transport.Listing
	key, reclaim, proof string

	sync.Mutex
	phase  C.int32_t
	ctx    context.Context
	cancel context.CancelFunc
	events [][]string
	peers  map[uint32]*peer
	invite string
	client *transport.Client
	dead   bool
}

var registry = struct {
	sync.Mutex
	next uint64
	m    map[uint64]*session
}{m: map[uint64]*session{}}

func num(i uint32) string { return strconv.FormatUint(uint64(i), 10) }
func (s *session) transition(e int) bool {
	n := C.krvn_transition_v1(s.phase, C.int32_t(e))
	if n < 0 {
		return false
	}
	s.phase = n
	return true
}
func (s *session) stop() {
	if s.cancel != nil {
		s.cancel()
	}
	s.transition(4)
	s.ctx = nil
	s.client = nil
	s.invite = ""
	s.listing = nil
	s.rooms = nil
	s.key = ""
	s.reclaim = ""
	s.proof = ""
	s.peers = nil
	s.events = nil
}
func (s *session) event(t string, id uint32, path, err string, rtt time.Duration) {
	if len(s.events) >= 128 {
		s.stop()
		s.events = [][]string{{"4", "0", "", "overload", "0"}}
		return
	}
	s.events = append(s.events, []string{t, num(id), path, err, strconv.FormatInt(rtt.Milliseconds(), 10)})
}
func (s *session) open(ctx context.Context, c transport.Config) {
	cl, err := transport.Open(ctx, c)
	s.Lock()
	if ctx != s.ctx {
		s.Unlock()
		if cl != nil {
			cl.Close()
		}
		return
	}
	if err != nil {
		s.transition(3)
		s.event("4", 0, "", "admission", 0)
		s.Unlock()
		return
	}
	defer cl.Close()
	s.transition(2)
	s.client = cl
	s.invite = cl.Invite
	s.key = cl.Successor
	s.event("1", 0, "", "", 0)
	s.Unlock()
	for {
		select {
		case <-ctx.Done():
			return
		case e, ok := <-cl.Events:
			s.Lock()
			if ctx != s.ctx {
				s.Unlock()
				return
			}
			if !ok || e.Err != nil || e.Conn == nil {
				s.event("4", e.Peer, "", "connection", 0)
				if !ok || e.Peer == 0 {
					s.transition(3)
					s.Unlock()
					return
				}
				s.Unlock()
				continue
			}
			if old := s.peers[e.Peer]; old != nil {
				old.cancel()
				delete(s.peers, e.Peer)
			}
			for oldID, old := range s.peers {
				if old.closed && len(old.down) == 0 && len(old.rest) == 0 {
					delete(s.peers, oldID)
				}
			}
			if len(s.peers) >= 31 {
				s.Unlock()
				e.Conn.Close()
				continue
			}
			pc, cancel := context.WithCancel(ctx)
			p := &peer{conn: e.Conn, cancel: cancel, path: e.Path, rtt: e.RTT, up: make(chan []byte, 16), down: make(chan []byte, 16), tx: make(chan []byte, 12), rx: make(chan []byte, 12)}
			s.peers[e.Peer] = p
			s.event("2", e.Peer, e.Path, "", e.RTT)
			s.Unlock()
			go s.pump(pc, p, e.Peer, cl)
		}
	}
}
func (s *session) pump(ctx context.Context, p *peer, id uint32, client *transport.Client) {
	go func() {
		defer p.cancel()
		for {
			buf := make([]byte, 32768)
			n, err := p.conn.Read(buf)
			if n > 0 {
				select {
				case p.down <- buf[:n]:
				case <-ctx.Done():
					return
				}
			}
			if err != nil {
				return
			}
		}
	}()
	go func() {
		defer p.cancel()
		for {
			select {
			case <-ctx.Done():
				return
			case b := <-p.up:
				for len(b) > 0 {
					n, e := p.conn.Write(b)
					if e != nil || n <= 0 {
						return
					}
					b = b[n:]
				}
			}
		}
	}()
	if d, ok := p.conn.(datagrams); ok {
		go func() {
			for {
				b, e := d.ReceiveDatagram(ctx)
				if e != nil {
					return
				}
				if len(b) > 1024 {
					continue
				}
				select {
				case p.rx <- bytes.Clone(b):
				default:
				}
			}
		}()
		go func() {
			for {
				select {
				case <-ctx.Done():
					return
				case b := <-p.tx:
					_ = d.SendDatagram(b)
				}
			}
		}()
	}
	<-ctx.Done()
	p.conn.Close()
	client.Drop(id)
	s.Lock()
	defer s.Unlock()
	if s.peers[id] == p {
		p.closed = true
		s.event("3", id, p.path, "", p.rtt)
	}
}
func fields(b []byte, cap C.uint32_t, n int) []string {
	if len(b) == 0 || b[len(b)-1] != 0 || C.krvn_fields_v1(C.uint32_t(len(b)), cap, C.uint32_t(bytes.Count(b, []byte{0})), C.uint32_t(n)) != 1 {
		return nil
	}
	return strings.Split(string(b[:len(b)-1]), "\x00")
}

//export krvn_v1
func krvn_v1(r *C.krvn_request) C.int32_t {
	if r == nil || r.op < C.KRVN_NEW || r.op > C.KRVN_UPDATE || r.length > r.capacity || r.capacity > 1<<20 || (r.capacity > 0 && r.buffer == nil) {
		return -2
	}
	op, id := int(r.op), uint32(r.peer)
	registry.Lock()
	if op == C.KRVN_NEW {
		defer registry.Unlock()
		if len(registry.m) >= 32 || registry.next == ^uint64(0) {
			return -3
		}
		registry.next++
		r.handle = C.uint64_t(registry.next)
		registry.m[registry.next] = &session{}
		return 1
	}
	s := registry.m[uint64(r.handle)]
	if op == C.KRVN_FREE {
		delete(registry.m, uint64(r.handle))
	}
	registry.Unlock()
	if s == nil {
		return -2
	}
	s.Lock()
	defer s.Unlock()
	if s.dead {
		return -2
	}
	buf := unsafe.Slice((*byte)(r.buffer), int(r.capacity))
	src := buf[:int(r.length)]
	out := func(v ...string) C.int32_t {
		b := strings.Join(v, "\x00") + "\x00"
		if len(b) > len(buf) {
			return -3
		}
		return C.int32_t(copy(buf, b))
	}
	switch op {
	case C.KRVN_FREE, C.KRVN_STOP, C.KRVN_LEAVE:
		s.stop()
		s.dead = op == C.KRVN_FREE
		s.event("5", 0, "", "", 0)
		return 1
	case C.KRVN_PARSE:
		v := fields(src, r.capacity, 1)
		if v == nil {
			return -2
		}
		a, e := transport.Parse(v[0])
		if e != nil {
			return -2
		}
		flag := "0"
		if a.RelayOnly {
			flag = "1"
		}
		return out(a.Broker, a.Pin, a.App, a.Code, flag)
	case C.KRVN_META:
		v := fields(src, r.capacity, 7)
		if v == nil || s.phase != 0 {
			return -2
		}
		game, eg := strconv.Atoi(v[2])
		rating, er := strconv.Atoi(v[3])
		d := &transport.Listing{Title: v[0], Region: v[1], Game: game, Rating: rating, Listed: v[4] == "1", Spectate: v[5] == "1", Pin: v[6]}
		if eg != nil || er != nil || !d.Valid() {
			return -2
		}
		s.listing = d
		return out("1")
	case C.KRVN_UPDATE:
		v := fields(src, r.capacity, 1)
		if v == nil || s.client == nil || !s.client.Update(int(id), v[0] == "1") {
			return -2
		}
		return out("1")
	case C.KRVN_RECLAIM:
		v := fields(src, r.capacity, 2)
		if v == nil || s.phase != 0 || s.listing == nil {
			return -2
		}
		s.reclaim, s.proof = v[0], v[1]
		return out("1")
	case C.KRVN_SUCCESSOR:
		return out(s.key)
	case C.KRVN_BROWSE:
		v := fields(src, r.capacity, 6)
		if v == nil || s.phase != 0 {
			return -2
		}
		rating, er := strconv.Atoi(v[4])
		game, eg := strconv.Atoi(v[5])
		if eg != nil || er != nil {
			return -2
		}
		if s.cancel != nil {
			s.cancel()
		}
		s.events = nil
		s.rooms = nil
		s.ctx, s.cancel = context.WithCancel(context.Background())
		go func(ctx context.Context) {
			rows, e := transport.Browse(ctx, transport.Config{Broker: v[0], App: v[1], CA: v[3]}, rating, game)
			s.Lock()
			defer s.Unlock()
			if s.ctx != ctx {
				return
			}
			if e != nil {
				s.event("4", 0, "", "directory", 0)
				return
			}
			s.rooms = rows
			s.event("6", 0, "", "", 0)
		}(s.ctx)
		return out("1")
	case C.KRVN_ROOM:
		if int(id) >= len(s.rooms) {
			return 0
		}
		d := s.rooms[id]
		flag := func(b bool) string {
			if b {
				return "1"
			}
			return "0"
		}
		return out(d.Code, d.Title, d.Region, strconv.Itoa(d.Game), strconv.Itoa(d.Rating), strconv.Itoa(d.Players), strconv.Itoa(d.Limit), flag(d.Locked), flag(d.RelayOnly), flag(d.Spectate), flag(d.SpectatorOnly))
	case C.KRVN_CREATE, C.KRVN_SHORT, C.KRVN_JOIN:
		var cfg transport.Config
		if op == C.KRVN_SHORT {
			v := fields(src, r.capacity, 8)
			if v == nil {
				return -2
			}
			cfg = transport.Config{Broker: v[0], App: v[1], Pin: v[2], Short: strings.ToUpper(strings.TrimSpace(v[3])), RelayOnly: v[4] != "0", Password: v[5], CA: v[6], Mode: v[7]}
		} else if op == C.KRVN_CREATE {
			v := fields(src, r.capacity, 8)
			if v == nil {
				return -2
			}
			limit, e := strconv.Atoi(v[7])
			if e != nil || limit < 2 || limit > 32 {
				return -2
			}
			cfg = transport.Config{Broker: v[0], App: v[1], Pin: v[2], RelayOnly: v[3] == "1", Password: v[4], CA: v[5], Mode: v[6], Limit: limit, Directory: s.listing, Reclaim: s.reclaim, Successor: s.proof}
			s.listing = nil
			s.reclaim = ""
			s.proof = ""
		} else {
			v := fields(src, r.capacity, 5)
			if v == nil {
				return -2
			}
			a, e := transport.Parse(v[0])
			if e != nil {
				return -2
			}
			cfg = transport.Config{Invite: v[0], App: a.App, Broker: a.Broker, Pin: a.Pin, RelayOnly: v[1] == "1", Password: v[2], CA: v[3], Mode: v[4]}
		}
		if !s.transition(1) {
			return -4
		}
		if s.cancel != nil {
			s.cancel()
		}
		s.events = nil
		s.peers = map[uint32]*peer{}
		s.ctx, s.cancel = context.WithCancel(context.Background())
		go s.open(s.ctx, cfg)
		return out("1")
	case C.KRVN_INVITE:
		return out(s.invite)
	case C.KRVN_POLL:
		if len(s.events) == 0 {
			return 0
		}
		n := out(s.events[0]...)
		if n > 0 {
			s.events = s.events[1:]
		}
		return n
	}
	p := s.peers[id]
	if p == nil {
		return -1
	}
	switch op {
	case C.KRVN_ACCEPT, C.KRVN_OPEN:
		p.active = true
		return 1
	case C.KRVN_STATS:
		return out("2", num(id), p.path, "", strconv.FormatInt(p.rtt.Milliseconds(), 10))
	case C.KRVN_CLOSE, C.KRVN_DISCONNECT:
		p.cancel()
		delete(s.peers, id)
		return 1
	}
	if !p.active {
		return -4
	}
	if len(buf) == 0 {
		return -2
	}
	switch op {
	case C.KRVN_WRITE, C.KRVN_SEND:
		if p.closed {
			return -1
		}
		if len(src) == 0 {
			return -2
		}
		q := p.up
		if op == C.KRVN_SEND {
			if _, ok := p.conn.(datagrams); !ok {
				return -5
			}
			if len(src) > 1024 {
				return -3
			}
			q = p.tx
		} else if len(src) > 32768 {
			src = src[:32768]
		}
		if len(q) == cap(q) {
			return 0
		}
		q <- bytes.Clone(src)
		return C.int32_t(len(src))
	case C.KRVN_READ:
		if len(p.rest) == 0 {
			select {
			case p.rest = <-p.down:
			default:
				if p.closed {
					return -1
				}
				return 0
			}
		}
		n := copy(buf, p.rest)
		p.rest = p.rest[n:]
		return C.int32_t(n)
	case C.KRVN_RECEIVE:
		if _, ok := p.conn.(datagrams); !ok {
			return -5
		}
		select {
		case b := <-p.rx:
			if len(b) > len(buf) {
				return -3
			}
			return C.int32_t(copy(buf, b))
		default:
			if p.closed {
				return -1
			}
			return 0
		}
	}
	return -2
}
func main() {}
