package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, shortestMatchingSubstring("abaacbaecebce", "ba*c*ce"), 8)
	equal(t, shortestMatchingSubstring("baccbaadbc", "cc*baa*adb"), -1)
	equal(t, shortestMatchingSubstring("a", "**"), 0)
	equal(t, shortestMatchingSubstring("madlogic", "*adlogi*"), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 4000; round++ {
		s := r.text(r.between(1, 10), "abc"[:r.between(1, 3)])
		p := r.text(r.between(0, 3), "ab") + "*" + r.text(r.between(0, 3), "ab") + "*" + r.text(r.between(0, 3), "ab")
		var matches func(s, p string) bool
		matches = func(s, p string) bool {
			if p == "" {
				return s == ""
			}
			if p[0] == '*' {
				return matches(s, p[1:]) || s != "" && matches(s[1:], p)
			}
			return s != "" && s[0] == p[0] && matches(s[1:], p[1:])
		}
		want := -1
		for i := range len(s) + 1 {
			for j := i; j <= len(s); j++ {
				if (want < 0 || j-i < want) && matches(s[i:j], p) {
					want = j - i
				}
			}
		}
		equal(t, shortestMatchingSubstring(s, p), want, s, p)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	s, third := strings.Repeat("a", n), strings.Repeat("a", 33333)
	equal(t, within(t, 100, func() int { return shortestMatchingSubstring(s, third+"*"+third+"*"+third[1:]) }), 99998)
	equal(t, within(t, 100, func() int { return shortestMatchingSubstring(s, "**") }), 0)
}
