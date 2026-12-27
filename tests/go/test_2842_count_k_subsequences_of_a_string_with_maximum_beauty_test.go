package solution

import (
	"math/bits"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countKSubsequencesWithMaxBeauty("bcca", 2), 4)
	equal(t, countKSubsequencesWithMaxBeauty("abbcd", 4), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		s := r.text(r.between(1, 11), "abcdef"[:r.between(1, 6)])
		k := r.between(1, min(len(s), 7))
		most, want := -1, 0
		for mask := range 1 << len(s) {
			if bits.OnesCount(uint(mask)) != k {
				continue
			}
			used, beauty, unique := map[byte]bool{}, 0, true
			for i := range len(s) {
				if mask>>i&1 == 1 {
					unique = unique && !used[s[i]]
					used[s[i]] = true
					beauty += strings.Count(s, s[i:i+1])
				}
			}
			switch {
			case !unique || beauty < most:
			case beauty > most:
				most, want = beauty, 1
			default:
				want++
			}
		}
		equal(t, countKSubsequencesWithMaxBeauty(s, k), want, s, k)
	}
}

func TestLarge(t *testing.T) {
	alphabet := "abcdefghijklmnopqrstuvwxyz"
	equal(t, countKSubsequencesWithMaxBeauty(alphabet, 13), 10400600)
	long := strings.Repeat(alphabet, 7692)
	equal(t, within(t, 50, func() int { return countKSubsequencesWithMaxBeauty(long, 27) }), 0)
	equal(t, countKSubsequencesWithMaxBeauty(long, 1), len(long))
}
