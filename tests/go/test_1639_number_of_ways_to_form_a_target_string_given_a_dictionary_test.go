package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numWays([]string{"acca", "bbbb", "caca"}, "aba"), 6)
	equal(t, numWays([]string{"abba", "baab"}, "bab"), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m := r.between(1, 6)
		words := make([]string, r.between(1, 4))
		for i := range words {
			words[i] = r.text(m, "abc")
		}
		target := r.text(r.between(1, 6), "abc")
		var form func(column int, rest string) int
		form = func(column int, rest string) int {
			if rest == "" {
				return 1
			}
			total := 0
			for k := column; k < m; k++ {
				for _, word := range words {
					if word[k] == rest[0] {
						total += form(k+1, rest[1:])
					}
				}
			}
			return total
		}
		equal(t, numWays(words, target), form(0, target), words, target)
	}
}

func TestLarge(t *testing.T) {
	words := make([]string, 1000)
	for i := range words {
		words[i] = strings.Repeat("a", 1000)
	}
	// Choose the columns, then any of the 1000 words for each one.
	want := 1
	for range 1000 {
		want = want * 1000 % 1000000007
	}
	equal(t, within(t, 100, func() int { return numWays(words, words[0]) }), want)
	equal(t, numWays(words, "a"), 1000000)
	within(t, 100, func() int { return numWays(words, words[0][:500]) })
	equal(t, numWays([]string{"a"}, "aa"), 0)
}
