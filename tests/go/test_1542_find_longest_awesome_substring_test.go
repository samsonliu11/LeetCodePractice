package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestAwesome("3242415"), 5)
	equal(t, longestAwesome("12345678"), 1)
	equal(t, longestAwesome("213123"), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		s := r.text(r.between(1, 14), "0123456789"[:r.between(1, 10)])
		want := 0
		for left := range s {
			for right := left + 1; right <= len(s); right++ {
				odd := 0
				for _, digit := range "0123456789" {
					odd += strings.Count(s[left:right], string(digit)) % 2
				}
				if odd <= 1 {
					want = max(want, right-left)
				}
			}
		}
		equal(t, longestAwesome(s), want, s)
	}
}

func TestLarge(t *testing.T) {
	s := strings.Repeat("0123456789", 10000)
	equal(t, within(t, 30, func() int { return longestAwesome(s) }), 100000)
	equal(t, longestAwesome(s[:99999]), 99999)
	equal(t, longestAwesome(s[:9]), 1)
}
