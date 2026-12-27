package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, lastSubstring("abab"), "bab")
	equal(t, lastSubstring("leetcode"), "tcode")
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 10000; round++ {
		s, want := r.text(r.between(1, 14), "abz"[:r.between(1, 3)]), ""
		for i := range s {
			want = max(want, s[i:])
		}
		equal(t, lastSubstring(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	const n = 400000
	a := strings.Repeat("a", n)
	equal(t, within(t, 50, func() string { return lastSubstring(a) }) == a, true)
	mixed := strings.Repeat("ab", n/2)
	equal(t, within(t, 50, func() string { return lastSubstring(mixed) }) == mixed[1:], true)
	late := a[1:] + "b"
	equal(t, within(t, 50, func() string { return lastSubstring(late) }), "b")
}
