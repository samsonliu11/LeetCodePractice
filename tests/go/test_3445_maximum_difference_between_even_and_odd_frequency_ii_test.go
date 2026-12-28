package solution

import (
	"math"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxDifference("12233", 4), -1)
	equal(t, maxDifference("1122211", 3), 1)
	equal(t, maxDifference("110", 3), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		s := r.text(r.between(3, 14), "01234"[:r.between(2, 5)])
		k, want := r.between(1, len(s)), math.MinInt
		for i := range s {
			for j := i + k; j <= len(s); j++ {
				for _, a := range "01234" {
					for _, b := range "01234" {
						x, y := strings.Count(s[i:j], string(a)), strings.Count(s[i:j], string(b))
						if x%2 == 1 && y%2 == 0 && y > 0 {
							want = max(want, x-y)
						}
					}
				}
			}
		}
		if want > math.MinInt {
			equal(t, maxDifference(s, k), want, s, k)
		}
	}
}

func TestLarge(t *testing.T) {
	n := 30000
	s := strings.Repeat("0", n-3) + "11" + "0"
	equal(t, within(t, 20, func() int { return maxDifference(s, 1) }), n-3-2)
	s = "00" + strings.Repeat("1", n-2)
	equal(t, within(t, 20, func() int { return maxDifference(s, n-1) }), n-3-2)
	within(t, 20, func() int { return maxDifference(strings.Repeat("01234", n/5), n/2) })
}
