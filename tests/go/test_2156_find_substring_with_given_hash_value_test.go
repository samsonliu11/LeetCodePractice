package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, subStrHash("leetcode", 7, 20, 2, 0), "ee")
	equal(t, subStrHash("fbxzaad", 31, 100, 3, 32), "fbx")
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		s := r.text(r.between(1, 12), "abyz")
		k := r.between(1, len(s))
		limit := r.pick(5, 1000000000)
		power, modulo := r.between(1, limit), r.between(1, limit)
		hash := func(part string) int {
			sum, factor := 0, 1%modulo
			for _, c := range part {
				sum = (sum + int(c-'a'+1)*factor) % modulo
				factor = factor * power % modulo
			}
			return sum
		}
		at := r.between(0, len(s)-k)
		wanted := hash(s[at : at+k])
		for at = 0; hash(s[at:at+k]) != wanted; {
			at++
		}
		equal(t, subStrHash(s, power, modulo, k, wanted), s[at:at+k], s, power, modulo, k)
	}
}

func TestLarge(t *testing.T) {
	s := strings.Repeat("z", 19999) + "a"
	equal(t, within(t, 20, func() string { return subStrHash(s, 1000000000, 999999999, 10000, 260000) }), s[:10000])
	equal(t, subStrHash(s, 1, 1, 20000, 0), s)
}
