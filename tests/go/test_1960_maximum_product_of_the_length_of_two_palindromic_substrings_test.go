package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxProduct("ababbb"), int64(9))
	equal(t, maxProduct("zaaaxbbby"), int64(9))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		s, want := r.text(r.between(2, 14), "abc"[:r.between(1, 3)]), int64(0)
		longest := func(part string) int64 {
			best := 0
			for i := range part {
				for j := i + 1; j <= len(part); j += 2 {
					mirrored := true
					for a, b := i, j-1; a < b; a, b = a+1, b-1 {
						mirrored = mirrored && part[a] == part[b]
					}
					if mirrored {
						best = max(best, j-i)
					}
				}
			}
			return int64(best)
		}
		for cut := 1; cut < len(s); cut++ {
			want = max(want, longest(s[:cut])*longest(s[cut:]))
		}
		equal(t, maxProduct(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	equal(t, within(t, 50, func() int64 { return maxProduct(strings.Repeat("a", n)) }), int64(49999*50001))
	equal(t, within(t, 50, func() int64 { return maxProduct(strings.Repeat("ab", n/2)) }), int64(49999*50001))
}
