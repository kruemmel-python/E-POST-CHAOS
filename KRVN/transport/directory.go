package transport

import (
	"context"
	"crypto/subtle"
	"net"
	"sort"
	"strings"
	"time"
	"unicode"
	"unicode/utf8"
)

type Listing struct {
	Title, Region, Code, Pin                           string
	Game, Rating, Players, Limit                       int
	Listed, Spectate, SpectatorOnly, Locked, RelayOnly bool
}

func (d Listing) Valid() bool {
	if len(d.Title) > 64 || !utf8.ValidString(d.Title) || strings.TrimSpace(d.Title) == "" || (d.Region != "" && !id(d.Region, 12)) || d.Game < 0 || d.Game > 9999 || d.Rating < 0 || d.Rating > 10000 {
		return false
	}
	for _, r := range d.Title {
		if !unicode.IsPrint(r) {
			return false
		}
	}
	return true
}

type succession struct {
	app, key string
	until    time.Time
}

func (s *Server) prune() {
	for k, v := range s.claims {
		if time.Now().After(v.until) {
			delete(s.claims, k)
		}
	}
}
func (s *Server) assign(r *room, f frame) bool {
	s.prune()
	if f.Code != "" || f.Successor != "" {
		v, ok := s.claims[f.Code]
		if !ok || r.listing == nil || v.app != f.App || subtle.ConstantTimeCompare([]byte(v.key), []byte(f.Successor)) != 1 {
			return false
		}
		delete(s.claims, f.Code)
		r.code = f.Code
	} else {
		for s.rooms[r.code] != nil || s.claims[r.code].key != "" {
			r.code = alias()
		}
	}
	if r.listing != nil {
		r.successor = randomToken()
	}
	return true
}
func (s *Server) directory(c net.Conn, f frame, src *source) {
	if !id(f.App, 64) {
		return
	}
	s.mu.Lock()
	if !src.browse.allow(1, 8) {
		s.mu.Unlock()
		return
	}
	var rooms []Listing
	for _, r := range s.rooms {
		if r.listing == nil || !r.listing.Listed || r.app != f.App || !r.expiry.After(time.Now()) {
			continue
		}
		d := *r.listing
		d.Players = len(r.members)
		d.Limit = r.limit
		d.Locked = len(r.hash) > 0
		d.Code = r.code
		d.RelayOnly = r.members[1].policy
		d.Pin = ""
		rooms = append(rooms, d)
	}
	s.mu.Unlock()
	for _, d := range rooms {
		if writeFrame(c, frame{Type: "room", Directory: &d}) != nil {
			return
		}
	}
	writeFrame(c, frame{Type: "end"})
}
func Browse(ctx context.Context, f Config, rating, game int) ([]Listing, error) {
	if !id(f.App, 64) || endpoint(f.Broker) == 0 || rating < 0 || rating > 10000 || game < -1 || game > 9999 {
		return nil, ErrProtocol
	}
	cl, e := configured(f)
	if e != nil {
		return nil, e
	}
	ctx, cancel := context.WithTimeout(ctx, 8*time.Second)
	defer cancel()
	t, e := cl.dial(ctx)
	if e != nil {
		return nil, e
	}
	defer t.Close()
	abort := context.AfterFunc(ctx, func() { t.Close() })
	defer abort()
	deadline, _ := ctx.Deadline()
	t.SetDeadline(deadline)
	if e = writeFrame(t, frame{Type: "browse", App: f.App}); e != nil {
		return nil, e
	}
	var out []Listing
	for i := 0; i <= 256; i++ {
		msg, e := readFrame(t)
		if e != nil {
			return nil, e
		}
		if msg.Type == "end" {
			distance := func(n int) int { return max(n-rating, rating-n) }
			sort.Slice(out, func(i, j int) bool {
				a, b := out[i], out[j]
				if (a.Players >= a.Limit) != (b.Players >= b.Limit) {
					return a.Players < a.Limit
				}
				if a.Locked != b.Locked {
					return !a.Locked
				}
				if distance(a.Rating) != distance(b.Rating) {
					return distance(a.Rating) < distance(b.Rating)
				}
				return a.Code < b.Code
			})
			return out, nil
		}
		d := msg.Directory
		if msg.Type != "room" || d == nil || !d.Valid() || !validAlias(d.Code) || d.Players < 1 || d.Players > d.Limit || d.Limit > 32 || !d.Listed {
			return nil, ErrProtocol
		}
		if game < 0 || game == d.Game {
			out = append(out, *d)
		}
	}
	return nil, ErrProtocol
}
