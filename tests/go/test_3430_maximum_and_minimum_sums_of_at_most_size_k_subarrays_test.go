package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minMaxSubarraySum([]int{1, 2, 3}, 2), int64(20))
	equal(t, minMaxSubarraySum([]int{1, -3, 1}, 2), int64(-6))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums, want := r.ints(r.between(1, 12), -5, 5), 0
		k := r.between(1, len(nums))
		for i := range nums {
			for j := i + 1; j <= min(i+k, len(nums)); j++ {
				want += slices.Max(nums[i:j]) + slices.Min(nums[i:j])
			}
		}
		equal(t, minMaxSubarraySum(nums, k), int64(want), nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 80000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = -1000000
	}
	equal(t, within(t, 10, func() int64 { return minMaxSubarraySum(nums, n) }), int64(-2000000*(n*(n+1)/2)))
	for i := range nums {
		nums[i] = i
	}
	// Two neighbors and singles: 2i for each i, plus i-1+i.
	equal(t, within(t, 10, func() int64 { return minMaxSubarraySum(nums, 2) }), int64(n*(n-1)+(n-1)*(n-1)))
}
