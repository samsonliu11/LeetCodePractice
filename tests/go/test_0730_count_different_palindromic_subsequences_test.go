package solution

import (
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countPalindromicSubsequences("bccb"), 6)
	equal(t, countPalindromicSubsequences("abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba"), 104860361)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 800; round++ {
		s := r.text(r.between(1, 11), "abcd"[:r.between(1, 4)])
		seen := map[string]bool{}
		for mask := 1; mask < 1<<len(s); mask++ {
			var word []byte
			for i := range len(s) {
				if mask>>i&1 == 1 {
					word = append(word, s[i])
				}
			}
			mirrored := slices.Clone(word)
			slices.Reverse(mirrored)
			if string(word) == string(mirrored) {
				seen[string(word)] = true
			}
		}
		equal(t, countPalindromicSubsequences(s), len(seen), s)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 200, func() int { return countPalindromicSubsequences(strings.Repeat("a", 1000)) }), 1000)
	within(t, 200, func() int { return countPalindromicSubsequences(newRandom().text(1000, "abcd")) })
}
