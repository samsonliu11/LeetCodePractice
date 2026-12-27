package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countSubarrays([]int{1, 3, 5, 2, 7, 5}, 1, 5), int64(2))
	equal(t, countSubarrays([]int{1, 1, 1, 1}, 1, 1), int64(10))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		nums, low, high, want := r.ints(r.between(2, 14), 1, 5), r.between(1, 5), r.between(1, 5), int64(0)
		for i := range nums {
			for j := i; j < len(nums); j++ {
				if slices.Min(nums[i:j+1]) == low && slices.Max(nums[i:j+1]) == high {
					want++
				}
			}
		}
		equal(t, countSubarrays(nums, low, high), want, nums, low, high)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := newRandom().ints(n, 1000000, 1000000)
	equal(t, within(t, 20, func() int64 { return countSubarrays(nums, 1000000, 1000000) }), int64(n*(n+1)/2))
	equal(t, countSubarrays(nums, 1, 1000000), int64(0))
}
