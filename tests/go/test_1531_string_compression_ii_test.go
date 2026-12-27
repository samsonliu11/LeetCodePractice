package solution

import (
	"slices"
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, getLengthOfOptimalCompression("aaabcccd", 2), 4)
	equal(t, getLengthOfOptimalCompression("aabbaa", 2), 2)
	equal(t, getLengthOfOptimalCompression("aaaaaaaaaaa", 0), 3)
}

func encoded(s []byte) int {
	size, run := 0, 0
	for i := range s {
		run++
		if i == len(s)-1 || s[i+1] != s[i] {
			size++
			if run > 1 {
				size += len(strconv.Itoa(run))
			}
			run = 0
		}
	}
	return size
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 600; round++ {
		s := r.text(r.between(1, 13), "abc"[:r.between(1, 3)])
		best := make([]int, len(s)+1)
		for i := range best {
			best[i] = 100
		}
		for mask := range 1 << len(s) {
			var kept []byte
			for i := range len(s) {
				if mask>>i&1 == 1 {
					kept = append(kept, s[i])
				}
			}
			removed := len(s) - len(kept)
			best[removed] = min(best[removed], encoded(kept))
		}
		for k := range best {
			equal(t, getLengthOfOptimalCompression(s, k), slices.Min(best[:k+1]), s, k)
		}
	}
}

func TestLarge(t *testing.T) {
	a := strings.Repeat("a", 100)
	equal(t, getLengthOfOptimalCompression(a, 0), 4)
	equal(t, getLengthOfOptimalCompression(a, 1), 3)
	equal(t, getLengthOfOptimalCompression(a, 91), 2)
	equal(t, getLengthOfOptimalCompression(a, 100), 0)
	within(t, 200, func() int { return getLengthOfOptimalCompression(newRandom().text(100, "ab"), 50) })
}
