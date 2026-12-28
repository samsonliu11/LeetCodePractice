package solution

import (
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxPalindromes("abaccdbbd", 3), 2)
	equal(t, maxPalindromes("adbcda", 2), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		s := r.text(r.between(1, 14), "abc")
		k := r.between(1, min(len(s), 5))
		best := make([]int, len(s)+1)
		for end := 1; end <= len(s); end++ {
			best[end] = best[end-1]
			for start := 0; start+k <= end; start++ {
				b := []byte(s[start:end])
				slices.Reverse(b)
				if string(b) == s[start:end] {
					best[end] = max(best[end], best[start]+1)
				}
			}
		}
		equal(t, maxPalindromes(s, k), best[len(s)], s, k)
	}
}

func TestLarge(t *testing.T) {
	a := strings.Repeat("a", 2000)
	equal(t, maxPalindromes(a, 1), 2000)
	equal(t, maxPalindromes(a, 1001), 1)
	// Mismatches sit in the middle, so every check runs to the center.
	s := strings.Repeat("a", 999) + "bc" + strings.Repeat("a", 999)
	equal(t, within(t, 50, func() int { return maxPalindromes(s, 1000) }), 0)
}
