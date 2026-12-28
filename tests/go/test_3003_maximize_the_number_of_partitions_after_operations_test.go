package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxPartitionsAfterOperations("accca", 2), 3)
	equal(t, maxPartitionsAfterOperations("aabaab", 3), 1)
	equal(t, maxPartitionsAfterOperations("xxyz", 1), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	partitions := func(s string, k int) int {
		count := 0
		for start := 0; start < len(s); count++ {
			seen := map[byte]bool{}
			for start < len(s) && (seen[s[start]] || len(seen) < k) {
				seen[s[start]] = true
				start++
			}
		}
		return count
	}
	alphabet := "abcdefghijklmnopqrstuvwxyz"
	for round := range 2500 {
		s, k := r.text(r.between(1, 12), alphabet[:r.between(1, 6)]), r.between(1, 5)
		if round%25 == 0 {
			// Use nearly all letters.
			s, k = r.text(80, alphabet), r.between(20, 26)
		}
		want := partitions(s, k)
		for i := range len(s) {
			for _, c := range alphabet {
				want = max(want, partitions(s[:i]+string(c)+s[i+1:], k))
			}
		}
		equal(t, maxPartitionsAfterOperations(s, k), want, s, k)
	}
}

func TestLarge(t *testing.T) {
	n := 10000
	equal(t, within(t, 10, func() int { return maxPartitionsAfterOperations(strings.Repeat("a", n), 1) }), 3)
	equal(t, maxPartitionsAfterOperations(strings.Repeat("ab", n/2), 1), n)
	equal(t, maxPartitionsAfterOperations(strings.Repeat("a", n), 26), 1)
	equal(t, maxPartitionsAfterOperations("z", 1), 1)
}
