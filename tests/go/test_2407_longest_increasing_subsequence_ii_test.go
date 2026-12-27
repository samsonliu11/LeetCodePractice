package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, lengthOfLIS([]int{4, 2, 1, 4, 3, 4, 5, 8, 15}, 3), 5)
	equal(t, lengthOfLIS([]int{7, 4, 5, 1, 8, 12, 4, 7}, 5), 4)
	equal(t, lengthOfLIS([]int{1, 5}, 1), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		nums, k := r.ints(r.between(1, 14), 1, r.pick(4, 15, 100000)), r.pick(1, 2, 5, 100000)
		best := make([]int, len(nums))
		for i, x := range nums {
			best[i] = 1
			for j, y := range nums[:i] {
				if y < x && x-y <= k {
					best[i] = max(best[i], best[j]+1)
				}
			}
		}
		equal(t, lengthOfLIS(nums, k), slices.Max(best), nums, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 300, func() int { return lengthOfLIS(nums, 1) }), n)
	equal(t, within(t, 300, func() int { return lengthOfLIS(nums, n) }), n)
}
