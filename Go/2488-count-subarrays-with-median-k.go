// Time: O(n)
// Space: O(n)
// Topic: Array, Prefix Sum, Counting

import "slices"

func countSubarrays(nums []int, k int) int {
	n := len(nums)
	position := slices.Index(nums, k)
	// Larger numbers minus smaller numbers around k must be 0 or 1.
	left := make([]int, 2*n+2)
	balance := n
	for i := position; i >= 0; i-- {
		if nums[i] > k {
			balance++
		} else if nums[i] < k {
			balance--
		}
		left[balance]++
	}
	total := 0
	balance = 0
	for i := position; i < n; i++ {
		if nums[i] > k {
			balance++
		} else if nums[i] < k {
			balance--
		}
		total += left[n-balance] + left[n+1-balance]
	}
	return total
}
