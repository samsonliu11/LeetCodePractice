package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestDecomposition("ghiabcdefhelloadamhelloabcdefghi"), 7)
	equal(t, longestDecomposition("merchant"), 1)
	equal(t, longestDecomposition("antaprezatepzapreanta"), 11)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		half := r.text(r.between(1, 6), "ab")
		text := half + r.text(r.between(0, 3), "ab") + half
		var best func(s string) int
		best = func(s string) int {
			if s == "" {
				return 0
			}
			most := 1
			for size := 1; 2*size <= len(s); size++ {
				if strings.HasPrefix(s, s[len(s)-size:]) {
					most = max(most, 2+best(s[size:len(s)-size]))
				}
			}
			return most
		}
		equal(t, longestDecomposition(text), best(text), text)
	}
}

func TestLarge(t *testing.T) {
	equal(t, longestDecomposition(strings.Repeat("a", 1000)), 1000)
	equal(t, within(t, 20, func() int { return longestDecomposition(strings.Repeat("a", 999) + "b") }), 1)
}
