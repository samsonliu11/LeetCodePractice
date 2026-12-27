package solution

import (
	"maps"
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, sorted(wordBreak("catsanddog", []string{"cat", "cats", "and", "sand", "dog"})), sorted([]string{"cats and dog", "cat sand dog"}))
	equal(t, sorted(wordBreak("pineapplepenapple", []string{"apple", "pen", "applepen", "pine", "pineapple"})), sorted([]string{"pine apple pen apple", "pineapple pen apple", "pine applepen apple"}))
	equal(t, sorted(wordBreak("catsandog", []string{"cats", "dog", "sand", "and", "cat"})), sorted([]string{}))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		s, set := r.text(r.between(1, 10), "ab"), map[string]bool{}
		for range r.between(1, 5) {
			set[r.text(r.between(1, 4), "ab")] = true
		}
		var want []string
		for mask := range 1 << (len(s) - 1) {
			var parts []string
			start := 0
			for i := range s {
				if i == len(s)-1 || mask>>i&1 == 1 {
					parts = append(parts, s[start:i+1])
					start = i + 1
				}
			}
			if !slices.ContainsFunc(parts, func(p string) bool { return !set[p] }) {
				want = append(want, strings.Join(parts, " "))
			}
		}
		dict := slices.Collect(maps.Keys(set))
		equal(t, sorted(wordBreak(s, dict)), sorted(want), s, dict)
	}
}

func TestLarge(t *testing.T) {
	s := strings.Repeat("a", 20)
	dict := []string{"a", "aa", "aaa"}
	equal(t, len(within(t, 500, func() []string { return wordBreak(s, dict) })), 121415)
	dict = append(dict, "aaaa", "aaaaa", "aaaaaa", "aaaaaaa", "aaaaaaaa")
	equal(t, len(within(t, 50, func() []string { return wordBreak(s[:19]+"b", dict) })), 0)
}
