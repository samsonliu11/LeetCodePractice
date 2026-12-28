package solution

import (
	"math/bits"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, palindromePartition("abc", 2), 1)
	equal(t, palindromePartition("aabbc", 3), 0)
	equal(t, palindromePartition("leetcode", 8), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		s := r.text(r.between(1, 10), "abc")
		k, want := r.between(1, len(s)), len(s)
		for mask := range 1 << (len(s) - 1) {
			if bits.OnesCount(uint(mask)) != k-1 {
				continue
			}
			first, count := 0, 0
			for i := range len(s) {
				if i == len(s)-1 || mask>>i&1 == 1 {
					for a, b := first, i; a < b; a, b = a+1, b-1 {
						if s[a] != s[b] {
							count++
						}
					}
					first = i + 1
				}
			}
			want = min(want, count)
		}
		equal(t, palindromePartition(s, k), want, s, k)
	}
}

func TestLarge(t *testing.T) {
	s := strings.Repeat("abcdefghijklmnopqrstuvwxyz", 4)[:100]
	equal(t, palindromePartition(s, 100), 0)
	equal(t, palindromePartition(s, 99), 1)
	// A part of length m costs m/2; only a part longer than 26 gains one equal pair back.
	equal(t, within(t, 50, func() int { return palindromePartition(s, 50) }), 24)
}
