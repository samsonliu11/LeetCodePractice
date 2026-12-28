// Time: O(n log n)
// Space: O(v), v = max(nums)
// Topic: Array, Binary Search, Sliding Window

import "slices"

func medianOfUniquenessArray(nums []int) int {
	n := len(nums)
	counts := make([]int32, slices.Max(nums)+1)
	half := (n*(n+1)/2 + 1) / 2
	// enough tells whether at least half of the subarrays have at most limit distinct numbers.
	enough := func(limit int) bool {
		clear(counts)
		total, left, distinct := 0, 0, 0
		for right, x := range nums {
			if counts[x] == 0 {
				distinct++
			}
			counts[x]++
			for distinct > limit {
				counts[nums[left]]--
				if counts[nums[left]] == 0 {
					distinct--
				}
				left++
			}
			total += right - left + 1
		}
		return total >= half
	}
	low, high := 1, n
	for low < high {
		middle := (low + high) / 2
		if enough(middle) {
			high = middle
		} else {
			low = middle + 1
		}
	}
	return low
}
