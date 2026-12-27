package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, distinctEchoSubstrings("abcabcabc"), 3)
	equal(t, distinctEchoSubstrings("leetcodeleetcode"), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		text := r.text(r.between(1, 16), "abc"[:r.between(1, 3)])
		seen := map[string]bool{}
		for i := range text {
			for half := 1; i+2*half <= len(text); half++ {
				if text[i:i+half] == text[i+half:i+2*half] {
					seen[text[i:i+2*half]] = true
				}
			}
		}
		equal(t, distinctEchoSubstrings(text), len(seen), text)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 100, func() int { return distinctEchoSubstrings(strings.Repeat("a", 2000)) }), 1000)
	// Every even half length gives two echoes, except that the whole text occurs once.
	equal(t, within(t, 100, func() int { return distinctEchoSubstrings(strings.Repeat("ab", 1000)) }), 999)
}
