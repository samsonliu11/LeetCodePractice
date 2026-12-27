package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, deleteString("abcabcdabc"), 2)
	equal(t, deleteString("aaabaab"), 4)
	equal(t, deleteString("aaaaa"), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		s := r.text(r.between(1, 14), "ab"[:r.between(1, 2)])
		var remove func(s string) int
		remove = func(s string) int {
			most := 1
			for size := 1; 2*size <= len(s); size++ {
				if strings.HasPrefix(s[size:], s[:size]) {
					most = max(most, 1+remove(s[size:]))
				}
			}
			return most
		}
		equal(t, deleteString(s), remove(s), s)
	}
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 200, func() int { return deleteString(strings.Repeat("a", 4000)) }), 4000)
	equal(t, within(t, 200, func() int { return deleteString(strings.Repeat("ab", 2000)) }), 2000)
}
