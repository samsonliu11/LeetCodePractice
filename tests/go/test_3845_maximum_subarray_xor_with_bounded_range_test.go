package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxXor([]int{5, 4, 5, 6}, 2), 7)
	equal(t, maxXor([]int{5, 4, 5, 6}, 1), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		limit := r.pick(7, 60, 32767)
		nums, k := r.ints(r.between(1, 14), 0, limit), r.between(0, limit)
		want := 0
		for left := range nums {
			value := 0
			for right := left; right < len(nums); right++ {
				value ^= nums[right]
				if window := nums[left : right+1]; slices.Max(window)-slices.Min(window) <= k {
					want = max(want, value)
				}
			}
		}
		equal(t, maxXor(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(40000, 0, 32767)
	equal(t, within(t, 150, func() int { return maxXor(nums, 32767) }), 32767)
	equal(t, within(t, 150, func() int { return maxXor(nums, 0) }), slices.Max(nums))
	for i := range nums {
		nums[i] = i % 32768
	}
	within(t, 150, func() int { return maxXor(nums, 100) })
}
