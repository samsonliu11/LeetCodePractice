package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, sumScores("babab"), int64(9))
	equal(t, sumScores("azbazbzaz"), int64(14))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		s, want := r.text(r.between(1, 16), "abc"[:r.between(1, 3)]), int64(0)
		for i := range s {
			for j := i; j < len(s) && s[j] == s[j-i]; j++ {
				want++
			}
		}
		equal(t, sumScores(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	equal(t, within(t, 50, func() int64 { return sumScores(strings.Repeat("a", n)) }), int64(n*(n+1)/2))
}
