package solution

import (
	"math/bits"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxIncreasingGroups([]int{1, 2, 5}), 3)
	equal(t, maxIncreasingGroups([]int{2, 1, 2}), 2)
	equal(t, maxIncreasingGroups([]int{1, 1}), 1)
}

func TestExhaustive(t *testing.T) {
	for code := range 5 * 5 * 5 * 5 {
		limits := []int{code%5 + 1, code/5%5 + 1, code/25%5 + 1, code / 125}
		if limits[3] == 0 {
			limits = limits[:3]
		}
		left := slices.Clone(limits)
		// Pick groups as subsets in order of growing size.
		var pick func(size int) int
		pick = func(size int) int {
			best := 0
			for mask := 1; mask < 1<<len(left); mask++ {
				count := bits.OnesCount(uint(mask))
				if count <= size {
					continue
				}
				fits := true
				for i := range left {
					fits = fits && (mask>>i&1 == 0 || left[i] > 0)
				}
				if !fits {
					continue
				}
				for i := range left {
					left[i] -= mask >> i & 1
				}
				best = max(best, 1+pick(count))
				for i := range left {
					left[i] += mask >> i & 1
				}
			}
			return best
		}
		equal(t, maxIncreasingGroups(limits), pick(0), limits)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	limits := make([]int, n)
	for i := range limits {
		limits[i] = 1000000000
	}
	equal(t, within(t, 100, func() int { return maxIncreasingGroups(limits) }), n)
	for i := range limits {
		limits[i] = 1
	}
	equal(t, within(t, 100, func() int { return maxIncreasingGroups(limits) }), 446)
}
