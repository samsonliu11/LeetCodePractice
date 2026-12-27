package solution

import (
	"fmt"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countAnagrams("too hot"), 18)
	equal(t, countAnagrams("aa"), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 200; round++ {
		words, want := make([]string, r.between(1, 3)), 1
		for i := range words {
			words[i] = r.text(r.between(1, 6), "abc")
			letters := make([]int, len(words[i]))
			for j, c := range words[i] {
				letters[j] = int(c)
			}
			seen := map[string]bool{}
			permute(letters, func(p []int) { seen[fmt.Sprint(p)] = true })
			want *= len(seen)
		}
		equal(t, countAnagrams(strings.Join(words, " ")), want, words)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 50, func() int { return countAnagrams(strings.Repeat("a", 100000)) }), 1)
	equal(t, within(t, 50, func() int { return countAnagrams(strings.Repeat("a", 99999) + "b") }), 100000)
}
