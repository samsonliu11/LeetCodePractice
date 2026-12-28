package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, uniqueLetterString("ABC"), 10)
	equal(t, uniqueLetterString("ABA"), 8)
	equal(t, uniqueLetterString("LEETCODE"), 92)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		s := r.text(r.between(1, 15), "ABCZ")
		want := 0
		for left := range s {
			for right := left + 1; right <= len(s); right++ {
				for c := 'A'; c <= 'Z'; c++ {
					if strings.Count(s[left:right], string(c)) == 1 {
						want++
					}
				}
			}
		}
		equal(t, uniqueLetterString(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	equal(t, within(t, 20, func() int { return uniqueLetterString(strings.Repeat("A", n)) }), n)
	want := 0
	s := strings.Repeat("ABCDEFGHIJKLMNOPQRSTUVWXYZ", 385)[:10000]
	for i := range len(s) {
		// The nearest equal letters are 26 positions away on both sides.
		want += min(i+1, 26) * min(len(s)-i, 26)
	}
	equal(t, uniqueLetterString(s), want)
}
