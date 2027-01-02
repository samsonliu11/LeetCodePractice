package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, largestVariance("aababbb"), 3)
	equal(t, largestVariance("abcde"), 0)
	equal(t, largestVariance("a"), 0)
	equal(t, largestVariance("aaaa"), 0)
	equal(t, largestVariance("baa"), 1)
	equal(t, largestVariance("aab"), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		s := r.text(r.between(1, 24), []string{"ab", "abc", "azm", "abcdefgh"}[r.Intn(4)])
		want := 0
		for i := range s {
			count := map[byte]int{}
			for j := i; j < len(s); j++ {
				count[s[j]]++
				low, high := len(s), 0
				for _, c := range count {
					low, high = min(low, c), max(high, c)
				}
				want = max(want, high-low)
			}
		}
		equal(t, largestVariance(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	const n = 10000
	r := newRandom()
	half := strings.Repeat("a", n/2)
	equal(t, within(t, 30, func() int { return largestVariance(half + "b" + half[1:]) }), n-2)
	equal(t, within(t, 30, func() int { return largestVariance(half + strings.Repeat("b", n/2)) }), n/2-1)
	equal(t, within(t, 30, func() int { return largestVariance(strings.Repeat("ab", n/2)) }), 1)
	within(t, 30, func() int { return largestVariance(r.text(n, "abcdefghijklmnopqrstuvwxyz")) })
}
