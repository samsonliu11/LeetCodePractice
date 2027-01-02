package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumScore("abacaba", "bzaa"), 1)
	equal(t, minimumScore("cde", "xyz"), 3)
	equal(t, minimumScore("abc", "abc"), 0)
	equal(t, minimumScore("a", "aa"), 1)
	equal(t, minimumScore("a", "b"), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 6000 {
		alphabet := []string{"ab", "abc", "abcdef"}[r.Intn(3)]
		s, u := r.text(r.between(1, 14), alphabet), r.text(r.between(1, 9), alphabet)
		want := len(u)
		// Try every set of removed characters.
		for removed := range 1 << len(u) {
			at, first, last := 0, -1, -1
			for i := range len(u) {
				if removed>>i&1 == 1 {
					if first < 0 {
						first = i
					}
					last = i
					continue
				}
				for at < len(s) && s[at] != u[i] {
					at++
				}
				at++
			}
			if at <= len(s) {
				score := 0
				if first >= 0 {
					score = last - first + 1
				}
				want = min(want, score)
			}
		}
		equal(t, minimumScore(s, u), want, s, u)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	a, b := strings.Repeat("a", n), strings.Repeat("b", n)
	equal(t, within(t, 30, func() int { return minimumScore(a, a) }), 0)
	equal(t, within(t, 30, func() int { return minimumScore(a, b) }), n)
	equal(t, within(t, 30, func() int { return minimumScore(a, a[1:]+"b") }), 1)
	equal(t, within(t, 30, func() int { return minimumScore(a[:n/2]+b[:n/2], b[:n/2]+a[:n/2]) }), n/2)
	equal(t, within(t, 30, func() int { return minimumScore(a[:n/2], a) }), n/2)
}
