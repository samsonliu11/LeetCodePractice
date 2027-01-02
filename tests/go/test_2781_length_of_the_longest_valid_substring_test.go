package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestValidSubstring("cbaaaabc", []string{"aaa", "cb"}), 4)
	equal(t, longestValidSubstring("leetcode", []string{"de", "le", "e"}), 4)
	equal(t, longestValidSubstring("a", []string{"a"}), 0)
	equal(t, longestValidSubstring("a", []string{"aa"}), 1)
	equal(t, longestValidSubstring("zzzzzzzzzzz", []string{"zzzzzzzzzz"}), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		alphabet := []string{"ab", "abc", "ayz"}[r.Intn(3)]
		word := r.text(r.between(1, 25), alphabet)
		forbidden := make([]string, r.between(1, 6))
		for i := range forbidden {
			forbidden[i] = r.text(r.between(1, r.pick(3, 10)), alphabet)
		}
		want := 0
		for i := range word {
			for j := i + 1; j <= len(word); j++ {
				valid := true
				for _, text := range forbidden {
					valid = valid && !strings.Contains(word[i:j], text)
				}
				if valid {
					want = max(want, j-i)
				}
			}
		}
		equal(t, longestValidSubstring(word, forbidden), want, word, forbidden)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	word := strings.Repeat("a", n)
	// Near misses of full length keep every window lookup busy.
	misses := make([]string, n)
	for i := range misses {
		misses[i] = "b" + r.text(9, "abcdefghij")
	}
	equal(t, within(t, 400, func() int { return longestValidSubstring(word, misses) }), n)
	misses[n/2] = "aaaaaaaaaa"
	equal(t, within(t, 400, func() int { return longestValidSubstring(word, misses) }), 9)
	mixed := r.text(n, "abcdefghij")
	equal(t, within(t, 400, func() int { return longestValidSubstring(mixed, []string{"k"}) }), n)
}
