package solution

import (
	"fmt"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, smallestUniqueSubarray([]int{3, 3, 3}), 3)
	equal(t, smallestUniqueSubarray([]int{2, 1, 2, 3, 3}), 1)
	equal(t, smallestUniqueSubarray([]int{1, 1, 2, 2, 1}), 2)
	equal(t, smallestUniqueSubarray([]int{100000}), 1)
	equal(t, smallestUniqueSubarray([]int{7, 7}), 2)
}

func reference(nums []int) int {
	for size := 1; ; size++ {
		count := map[string]int{}
		for i := 0; i+size <= len(nums); i++ {
			count[fmt.Sprint(nums[i:i+size])]++
		}
		for _, c := range count {
			if c == 1 {
				return size
			}
		}
	}
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums := r.ints(r.between(1, 30), 1, r.between(1, 4))
		if r.Intn(2) == 0 {
			// Repeating a block makes long repeated subarrays.
			nums = append(nums, nums...)
			nums = nums[:r.between(1, len(nums))]
		}
		if r.Intn(4) == 0 {
			for i := range nums {
				nums[i] += 99996
			}
		}
		equal(t, smallestUniqueSubarray(nums), reference(nums), nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	equal(t, within(t, 800, func() int { return smallestUniqueSubarray(make1(n)) }), n)
	// A square's longest repeated subarray is a half, so one more element is always unique.
	half := r.ints(n/2, 1, 100000)
	equal(t, within(t, 800, func() int { return smallestUniqueSubarray(append(half, half...)) }) <= n/2+1, true)
	// In a run with one foreign value, that value alone is unique.
	marked := make1(n)
	marked[n/3] = 2
	equal(t, within(t, 800, func() int { return smallestUniqueSubarray(marked) }), 1)
	// With period p, start p-1 has no copy to its left, and none to its right beyond length n-2p+1.
	periodic := make([]int, n)
	for i := range periodic {
		periodic[i] = i%1000 + 1
	}
	equal(t, within(t, 800, func() int { return smallestUniqueSubarray(periodic) }), n-2*1000+2)
	within(t, 800, func() int { return smallestUniqueSubarray(r.ints(n, 1, 2)) })
}

func make1(n int) []int {
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1
	}
	return nums
}
