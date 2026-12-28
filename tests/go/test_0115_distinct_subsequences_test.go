package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numDistinct("rabbbit", "rabbit"), 3)
	equal(t, numDistinct("babgbag", "bag"), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		a, b := r.text(r.between(1, 11), "abB"), r.text(r.between(1, 4), "abB")
		want := 0
		for mask := range 1 << len(a) {
			var kept []byte
			for i := range len(a) {
				if mask>>i&1 == 1 {
					kept = append(kept, a[i])
				}
			}
			if string(kept) == b {
				want++
			}
		}
		equal(t, numDistinct(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	a := strings.Repeat("a", 1000)
	equal(t, within(t, 20, func() int { return numDistinct(a, a) }), 1)
	equal(t, numDistinct(a, a[:3]), 1000*999*998/6)
	// Intermediate counts such as C(999, 500) exceed 64 bits here.
	equal(t, within(t, 20, func() int { return numDistinct(a, a[:998]) }), 499500)
	equal(t, numDistinct("a", a), 0)
}
