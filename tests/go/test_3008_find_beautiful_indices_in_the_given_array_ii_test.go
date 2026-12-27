package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, beautifulIndices("isawsquirrelnearmysquirrelhouseohmy", "my", "squirrel", 15), []int{16, 33})
	equal(t, beautifulIndices("abcd", "a", "a", 4), []int{0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		s := r.text(r.between(1, 16), "ab"[:r.between(1, 2)])
		a, b, k := r.text(r.between(1, 4), "ab"), r.text(r.between(1, 4), "ab"), r.between(1, len(s))
		want := []int{}
		for i := range s {
			near := false
			for j := max(0, i-k); j <= min(len(s)-1, i+k); j++ {
				near = near || strings.HasPrefix(s[j:], b)
			}
			if near && strings.HasPrefix(s[i:], a) {
				want = append(want, i)
			}
		}
		equal(t, beautifulIndices(s, a, b, k), want, s, a, b, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 500000
	s := strings.Repeat("a", n)
	equal(t, len(within(t, 200, func() []int { return beautifulIndices(s, s[:n/2], s[:n/2], 1) })), n/2+1)
	equal(t, len(within(t, 200, func() []int { return beautifulIndices(s, s[:n/2]+"b", s, n) })), 0)
}
