package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, distinctSubseqII("abc"), 7)
	equal(t, distinctSubseqII("aba"), 6)
	equal(t, distinctSubseqII("aaa"), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		s := r.text(r.between(1, 10), "abcz"[:r.between(1, 4)])
		seen := map[string]bool{}
		for mask := 1; mask < 1<<len(s); mask++ {
			word := ""
			for i := range len(s) {
				if mask>>i&1 == 1 {
					word += s[i : i+1]
				}
			}
			seen[word] = true
		}
		equal(t, distinctSubseqII(s), len(seen), s)
	}
}

func TestLarge(t *testing.T) {
	equal(t, distinctSubseqII(strings.Repeat("a", 2000)), 2000)
	s := newRandom().text(2000, "abcdefghijklmnopqrstuvwxyz")
	// The number of subsequences starting at each index depends on the next occurrences only.
	starts, total := map[byte]int{}, 0
	for i := len(s) - 1; i >= 0; i-- {
		fresh := total + 1
		total = (total + fresh - starts[s[i]] + 1_000_000_007) % 1_000_000_007
		starts[s[i]] = fresh
	}
	equal(t, within(t, 20, func() int { return distinctSubseqII(s) }), total)
}
