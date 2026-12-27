package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, getMaxRepetitions("acb", 4, "ab", 2), 2)
	equal(t, getMaxRepetitions("acb", 1, "acb", 1), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		a, b := r.text(r.between(1, 6), "abc"), r.text(r.between(1, 5), "abc")
		n1, n2 := r.between(1, 9), r.between(1, 3)
		long, unit := strings.Repeat(a, n1), strings.Repeat(b, n2)
		want := 0
		for {
			pattern, at := strings.Repeat(unit, want+1), 0
			for i := range long {
				if at < len(pattern) && long[i] == pattern[at] {
					at++
				}
			}
			if at < len(pattern) {
				break
			}
			want++
		}
		equal(t, getMaxRepetitions(a, n1, b, n2), want, a, n1, b, n2)
	}
}

func TestLarge(t *testing.T) {
	a := strings.Repeat("a", 100)
	equal(t, within(t, 100, func() int { return getMaxRepetitions(a, 1000000, "a", 1) }), 100000000)
	equal(t, within(t, 100, func() int { return getMaxRepetitions(a, 1000000, a[1:]+"b", 1) }), 0)
}
