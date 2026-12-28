package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minInsertions("zzazz"), 0)
	equal(t, minInsertions("mbadm"), 2)
	equal(t, minInsertions("leetcode"), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		s := r.text(r.between(1, 12), "abcd")
		// Every letter outside a palindromic subsequence needs one partner.
		longest := 0
		for mask := range 1 << len(s) {
			var part []byte
			for i := range len(s) {
				if mask>>i&1 == 1 {
					part = append(part, s[i])
				}
			}
			valid := true
			for i := range part {
				valid = valid && part[i] == part[len(part)-1-i]
			}
			if valid {
				longest = max(longest, len(part))
			}
		}
		equal(t, minInsertions(s), len(s)-longest, s)
	}
}

func TestLarge(t *testing.T) {
	s := strings.Repeat("ab", 250)
	equal(t, within(t, 20, func() int { return minInsertions(s) }), 1)
	equal(t, minInsertions(strings.Repeat("a", 250)+strings.Repeat("b", 250)), 250)
	equal(t, minInsertions("q"), 0)
}
