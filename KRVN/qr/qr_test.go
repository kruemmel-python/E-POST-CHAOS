package qr

import (
	"crypto/sha256"
	"fmt"
	"strings"
	"testing"
)

func TestMatrix(t *testing.T) {
	// Reference matrix generated independently with Python qrcode, version 10-L, mask 0.
	s := "KRVNP1." + strings.Repeat("x", 264)
	if fmt.Sprintf("%x", sha256.Sum256([]byte(Bitmap(s)))) != "6d58c4b558774d28cd2752b594e9bd38ad4b1c6504625ad8f297a8bac9576897" || Bitmap(s+"x") != "" || Bitmap("") != "" {
		t.Fatal("matrix")
	}
}
