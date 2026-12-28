package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, beautifulSubstrings("baeyh", 2), int64(2))
	equal(t, beautifulSubstrings("abba", 1), int64(3))
	equal(t, beautifulSubstrings("bcdf", 1), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		s, k := r.text(r.between(1, 30), "aeioubcz"), r.pick(1, 2, 3, 4, 8, 9, 12, 16, 25)
		want := int64(0)
		for i := range s {
			vowels, consonants := 0, 0
			for _, c := range s[i:] {
				if strings.ContainsRune("aeiou", c) {
					vowels++
				} else {
					consonants++
				}
				if vowels == consonants && vowels*consonants%k == 0 {
					want++
				}
			}
		}
		equal(t, beautifulSubstrings(s, k), want, s, k)
	}
}

func TestLarge(t *testing.T) {
	// In an alternating string of 2m letters all even lengths are balanced.
	s := strings.Repeat("ab", 25000)
	for _, test := range [][2]int{{1, 1}, {1000, 100}, {997, 997}, {961, 31}} {
		want := 0
		for length := 2 * test[1]; length <= len(s); length += 2 * test[1] {
			want += len(s) - length + 1
		}
		equal(t, within(t, 5, func() int64 { return beautifulSubstrings(s, test[0]) }), int64(want), test)
	}
	equal(t, beautifulSubstrings(strings.Repeat("a", 50000), 1), int64(0))
}
