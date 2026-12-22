// Package qr encodes a single byte segment, QR Model 2 version 10-L, mask 0.
// The caller draws a four-module quiet zone around the 57x57 bitmap.
package qr

func mul(a, b byte) byte {
	var v byte
	for b != 0 {
		if b&1 != 0 {
			v ^= a
		}
		b >>= 1
		high := a & 128
		a <<= 1
		if high != 0 {
			a ^= 0x1d
		}
	}
	return v
}
func parity(data []byte) []byte {
	var gen [19]byte
	gen[0] = 1
	root := byte(1)
	for i := 1; i <= 18; i++ {
		for j := i; j > 0; j-- {
			gen[j] ^= mul(gen[j-1], root)
		}
		root = mul(root, 2)
	}
	b := make([]byte, len(data)+18)
	copy(b, data)
	for i := range data {
		x := b[i]
		for j, c := range gen {
			b[i+j] ^= mul(c, x)
		}
	}
	return b[len(data):]
}
func words(s string) []byte {
	// 4 mode bits + 16 length bits + data + 4 terminator bits
	b := []byte{0x40 | byte(len(s)>>12), byte(len(s) >> 4), byte(len(s) << 4)}
	for i := 0; i < len(s); i++ {
		b[len(b)-1] |= s[i] >> 4
		b = append(b, s[i]<<4)
	}
	for pad := byte(236); len(b) < 274; pad ^= 236 ^ 17 {
		b = append(b, pad)
	}
	blocks := [][]byte{b[:68], b[68:136], b[136:205], b[205:]}
	var ecc [][]byte
	for _, d := range blocks {
		ecc = append(ecc, parity(d))
	}
	var out []byte
	for _, group := range [][][]byte{blocks, ecc} {
		for i := 0; i < len(group[3]); i++ {
			for _, d := range group {
				if i < len(d) {
					out = append(out, d[i])
				}
			}
		}
	}
	return out
}
func Bitmap(s string) string {
	if len(s) == 0 || len(s) > 271 {
		return ""
	}
	const n = 57
	var m [n * n]byte
	put := func(x, y int, black bool) {
		if x < 0 || y < 0 || x >= n || y >= n {
			return
		}
		v := byte('0')
		if black {
			v = '1'
		}
		m[n*y+x] = v
	}
	for i := 0; i < n; i++ {
		put(i, 6, i%2 == 0)
		put(6, i, i%2 == 0)
	}
	square := func(cx, cy, r int, finder bool) {
		for y := -r; y <= r; y++ {
			for x := -r; x <= r; x++ {
				d := max(x, -x, y, -y)
				put(cx+x, cy+y, d != 1 && !finder || finder && d != 2 && d != 4)
			}
		}
	}
	square(3, 3, 4, true)
	square(53, 3, 4, true)
	square(3, 53, 4, true)
	for _, x := range []int{6, 28, 50} {
		for _, y := range []int{6, 28, 50} {
			if x == 6 && y != 28 || x == 50 && y == 6 {
				continue
			}
			square(x, y, 2, false)
		}
	}
	for i := 0; i < 18; i++ {
		bit := 0xa4d3&(1<<i) != 0
		x, y := n-11+i%3, i/3
		put(x, y, bit)
		put(y, x, bit)
	}
	for i := 0; i < 15; i++ {
		bit := 0x77c4&(1<<i) != 0
		switch {
		case i < 6:
			put(8, i, bit)
		case i < 8:
			put(8, i+1, bit)
		case i == 8:
			put(7, 8, bit)
		default:
			put(14-i, 8, bit)
		}
		if i < 8 {
			put(n-1-i, 8, bit)
		} else {
			put(8, n-15+i, bit)
		}
	}
	put(8, n-8, true)
	data := words(s)
	pos := 0
	up := true
	for right := n - 1; right > 0; right -= 2 {
		if right == 6 {
			right--
		}
		for i := 0; i < n; i++ {
			y := i
			if up {
				y = n - 1 - i
			}
			for x := right; x >= right-1; x-- {
				if m[y*n+x] != 0 {
					continue
				}
				bit := data[pos/8]&(128>>(pos%8)) != 0
				put(x, y, bit != ((x+y)%2 == 0))
				pos++
			}
		}
		up = !up
	}
	return string(m[:])
}
