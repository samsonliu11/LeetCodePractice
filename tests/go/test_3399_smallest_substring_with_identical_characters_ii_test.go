package solution

import (
	"math/bits"
	"slices"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minLength("000001", 1), 2)
	equal(t, minLength("0000", 2), 1)
	equal(t, minLength("0101", 0), 1)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 10; n++ {
		longest := make([]int, 1<<n)
		for mask := range longest {
			run := 0
			for i := range n {
				if i > 0 && mask>>i&1 == mask>>(i-1)&1 {
					run++
				} else {
					run = 1
				}
				longest[mask] = max(longest[mask], run)
			}
		}
		for start := range longest {
			best := make([]int, n+1)
			for i := range best {
				best[i] = n
			}
			for mask, length := range longest {
				flips := bits.OnesCount(uint(mask ^ start))
				best[flips] = min(best[flips], length)
			}
			s := make([]byte, n)
			for i := range s {
				s[i] = '0' + byte(start>>i&1)
			}
			for ops := range best {
				equal(t, minLength(string(s), ops), slices.Min(best[:ops+1]), string(s), ops)
			}
		}
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	zeros := strings.Repeat("0", n)
	equal(t, within(t, 50, func() int { return minLength(zeros, 0) }), n)
	equal(t, within(t, 50, func() int { return minLength(zeros, 1) }), n/2)
	equal(t, within(t, 50, func() int { return minLength(zeros, n/2) }), 1)
	equal(t, within(t, 50, func() int { return minLength(zeros, n/2-1) }), 2)
}
