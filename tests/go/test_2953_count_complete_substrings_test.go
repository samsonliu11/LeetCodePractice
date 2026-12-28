package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countCompleteSubstrings("igigee", 2), 3)
	equal(t, countCompleteSubstrings("aaabbbccc", 3), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2500 {
		word, k := r.text(r.between(1, 16), []string{"ab", "abc", "acegz", "abcdef"}[r.Intn(4)]), r.between(1, 3)
		k = min(k, len(word))
		want := 0
		for i := range word {
			for j := i + 1; j <= len(word); j++ {
				complete := true
				for at, c := range word[i:j] {
					complete = complete && strings.Count(word[i:j], string(c)) == k
					if at > 0 {
						gap := int(word[i+at]) - int(word[i+at-1])
						complete = complete && -2 <= gap && gap <= 2
					}
				}
				if complete {
					want++
				}
			}
		}
		equal(t, countCompleteSubstrings(word, k), want, word, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	equal(t, within(t, 30, func() int { return countCompleteSubstrings(strings.Repeat("a", n), 1) }), n)
	// Going up and down the alphabet in steps of two.
	round := "acegikmoqsuwyzxvtrpnljhfdb"
	word := strings.Repeat(round, n/26)
	within(t, 60, func() int { return countCompleteSubstrings(word, 1) })
	// All 26 letters fit once from every start; every shorter window has distinct letters too.
	want := 0
	for size := 1; size <= 26; size++ {
		want += len(word) - size + 1
	}
	equal(t, countCompleteSubstrings(word, 1), want)
	equal(t, countCompleteSubstrings(strings.Repeat("a", n), n), 1)
}
