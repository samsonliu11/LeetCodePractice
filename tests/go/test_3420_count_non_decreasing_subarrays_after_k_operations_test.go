package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countNonDecreasingSubarrays([]int{6, 3, 1, 2, 4, 4}, 7), int64(17))
	equal(t, countNonDecreasingSubarrays([]int{6, 3, 1, 3, 6}, 4), int64(12))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		nums, k, want := r.ints(r.between(1, 13), 1, r.pick(5, 20)), r.between(1, r.pick(10, 80)), int64(0)
		for i := range nums {
			cost, highest := 0, 0
			for _, x := range nums[i:] {
				highest = max(highest, x)
				if cost += highest - x; cost <= k {
					want++
				}
			}
		}
		kept := slices.Clone(nums)
		equal(t, countNonDecreasingSubarrays(nums, k), want, nums, k)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	equal(t, within(t, 50, func() int64 { return countNonDecreasingSubarrays(r.ints(n, 1, 1), 1) }), int64(n*(n+1)/2))
	down := make([]int, n)
	for i := range down {
		down[i] = 1000000000 - i
	}
	// A run of m falling values costs m(m-1)/2.
	equal(t, within(t, 50, func() int64 { return countNonDecreasingSubarrays(down, 4950) }), int64(100*n-99*100/2))
	within(t, 50, func() int64 { return countNonDecreasingSubarrays(r.ints(n, 1, 1000000000), 1000000000) })
}
