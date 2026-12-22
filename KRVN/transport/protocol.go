// Package transport implements private star rooms, never OS routing.
package transport

import (
	"bytes"
	"crypto/rand"
	"crypto/sha256"
	"encoding/base32"
	"encoding/base64"
	"encoding/binary"
	"encoding/json"
	"errors"
	"io"
	"net"
	"regexp"
	"strconv"
	"strings"
	"time"
)

const (
	maxFrame = 4096
	prefix   = "KRVN1."
	maxTTL   = 24 * time.Hour
)

var (
	ErrProtocol = errors.New("krvn: protocol")
	ErrInvite   = errors.New("krvn: invalid or expired invitation")
	ErrDenied   = errors.New("krvn: admission denied")
	ErrFull     = errors.New("krvn: room full")
	ErrPath     = errors.New("krvn: path unavailable")
	ErrBusy     = errors.New("krvn: overloaded")
	ErrClosed   = errors.New("krvn: closed")
	safe        = regexp.MustCompile("^[A-Za-z0-9._-]+$")
	label       = regexp.MustCompile("^[A-Za-z0-9]([A-Za-z0-9-]{0,61}[A-Za-z0-9])?$")
	b32         = base32.StdEncoding.WithPadding(base32.NoPadding)
	raw         = base64.RawURLEncoding.Strict()
)

type Invitation struct {
	Broker                string
	UDPPort               int
	App, Pin, Code, Token string
	Expiry                int64
	RelayOnly             bool
}

func (v Invitation) String() string       { return "[KRVN invitation]" }
func encode(v any) []byte                 { b, _ := json.Marshal(v); return b }
func (v Invitation) FormatInvite() string { return prefix + raw.EncodeToString(encode(v)) }
func endpoint(s string) int {
	h, p, e := net.SplitHostPort(s)
	n, err := strconv.Atoi(p)
	if e != nil || err != nil || n < 1 || n > 65535 || strconv.Itoa(n) != p || len(h) == 0 || len(h) > 253 || net.JoinHostPort(h, p) != s {
		return 0
	}
	if ip := net.ParseIP(h); ip != nil {
		if ip.IsUnspecified() || ip.IsMulticast() || ip.IsLinkLocalUnicast() || ip.String() != h {
			return 0
		}
	} else {
		if !strings.ContainsAny(h, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") {
			return 0
		}
		for _, l := range strings.Split(h, ".") {
			if !label.MatchString(l) {
				return 0
			}
		}
	}
	return n
}
func id(s string, n int) bool { return len(s) <= n && safe.MatchString(s) }
func randomKey() (k [32]byte) { rand.Read(k[:]); return }
func randomToken() string     { k := randomKey(); return raw.EncodeToString(k[:]) }
func validToken(s string) bool {
	b, e := raw.DecodeString(s)
	return e == nil && len(s) == 43 && len(b) == 32
}
func checksum(s string) string { b := sha256.Sum256([]byte(s)); return b32.EncodeToString(b[:])[:2] }
func alias() string {
	var b [5]byte
	rand.Read(b[:])
	s := b32.EncodeToString(b[:])
	return s + checksum(s)
}
func validAlias(s string) bool {
	if len(s) != 10 || s[8:] != checksum(s[:8]) {
		return false
	}
	b, e := b32.DecodeString(s[:8])
	return e == nil && len(b) == 5
}
func Parse(s string) (Invitation, error) {
	var v Invitation
	if len(s) > 1536 || !strings.HasPrefix(s, prefix) {
		return v, ErrInvite
	}
	b, e := raw.DecodeString(s[len(prefix):])
	now := time.Now()
	if e != nil || json.Unmarshal(b, &v) != nil || v.FormatInvite() != s || endpoint(v.Broker) == 0 || v.UDPPort < 1 || v.UDPPort > 65535 || !id(v.App, 64) || !id(v.Pin, 128) || !validAlias(v.Code) || !validToken(v.Token) || v.Expiry <= now.Unix() || v.Expiry > now.Add(maxTTL+time.Minute).Unix() {
		return Invitation{}, ErrInvite
	}
	return v, nil
}

type frame struct {
	Type, App, Mode       string
	Policy                bool
	Code, Token, Password string
	Limit                 int
	Peer                  uint32
	Session               string
	Expiry                int64
	Directory             *Listing `json:",omitempty"`
	Successor             string   `json:",omitempty"`
}

func writeFrame(w io.Writer, f frame) error {
	body := encode(f)
	if len(body) > maxFrame || len(body) == 0 {
		return ErrProtocol
	}
	head := []byte{'K', 'R', 1, 0, 0, 0}
	binary.BigEndian.PutUint16(head[4:], uint16(len(body)))
	_, e := io.Copy(w, bytes.NewReader(append(head, body...)))
	return e
}
func readFrame(r io.Reader) (frame, error) {
	var h [6]byte
	var f frame
	if _, e := io.ReadFull(r, h[:]); e != nil {
		return f, e
	}
	n := binary.BigEndian.Uint16(h[4:])
	if string(h[:4]) != "KR\x01\x00" || n == 0 || n > maxFrame {
		return f, ErrProtocol
	}
	b := make([]byte, n)
	if _, e := io.ReadFull(r, b); e != nil {
		return f, e
	}
	if json.Unmarshal(b, &f) != nil || !bytes.Equal(encode(f), b) {
		return frame{}, ErrProtocol
	}
	return f, nil
}
func modeOK(m string) bool { return m == "auto" || m == "tcp" || m == "relay" || m == "direct" }
func negotiate(a, b string, private bool) (string, bool) {
	if a == "auto" {
		a = b
	}
	if b != "auto" && a != b || a == "direct" && private {
		return "", false
	}
	return a, true
}
