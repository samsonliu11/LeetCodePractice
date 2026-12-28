package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestPalindrome("cacb", "cbba"), 5)
	equal(t, longestPalindrome("ab", "ab"), 3)
	equal(t, longestPalindrome("aa", "bb"), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 800 {
		a, b := r.text(r.between(1, 6), "abc"), r.text(r.between(1, 6), "abcd")
		want := 0
		for mask := range 1 << (len(a) + len(b)) {
			if mask&(1<<len(a)-1) == 0 || mask>>len(a) == 0 {
				continue
			}
			var part []byte
			for i := range len(a) + len(b) {
				if mask>>i&1 == 1 {
					part = append(part, (a + b)[i])
				}
			}
			valid := true
			for i := range part {
				valid = valid && part[i] == part[len(part)-1-i]
			}
			if valid {
				want = max(want, len(part))
			}
		}
		equal(t, longestPalindrome(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	a := strings.Repeat("a", 1000)
	equal(t, within(t, 50, func() int { return longestPalindrome(a, a) }), 2000)
	equal(t, within(t, 50, func() int { return longestPalindrome(a, strings.Repeat("b", 1000)) }), 0)
	equal(t, longestPalindrome("b"+a[:999], strings.Repeat("c", 999)+"b"), 1001)
}
