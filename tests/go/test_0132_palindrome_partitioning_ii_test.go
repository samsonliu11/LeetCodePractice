package solution

import (
	"math/bits"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCut("aab"), 1)
	equal(t, minCut("a"), 0)
	equal(t, minCut("ab"), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		s := r.text(r.between(1, 12), r.text(3, "abc"))
		want := len(s)
		for mask := range 1 << (len(s) - 1) {
			first, valid := 0, true
			for i := range len(s) {
				if i == len(s)-1 || mask>>i&1 == 1 {
					for a, b := first, i; a < b; a, b = a+1, b-1 {
						valid = valid && s[a] == s[b]
					}
					first = i + 1
				}
			}
			if valid {
				want = min(want, bits.OnesCount(uint(mask)))
			}
		}
		equal(t, minCut(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	a := strings.Repeat("a", 2000)
	equal(t, within(t, 50, func() int { return minCut(a) }), 0)
	equal(t, within(t, 50, func() int { return minCut(a[:1999] + "b") }), 1)
	equal(t, minCut(strings.Repeat("abc", 666)), 1997)
}
