// Time: O(n log n)
// Space: O(n)
// Topic: Array, Sorting, Prefix Sum, Sliding Window

import "slices"

func maxFrequencyScore(nums []int, k int64) int {
	ordered := slices.Clone(nums)
	slices.Sort(ordered)
	prefix := make([]int, len(nums)+1)
	for i, x := range ordered {
		prefix[i+1] = prefix[i] + x
	}
	left := 0
	for right := range ordered {
		// Moving everything in the window to its median is the cheapest choice.
		middle := (left + right) / 2
		below := ordered[middle]*(middle-left) - (prefix[middle] - prefix[left])
		above := prefix[right+1] - prefix[middle+1] - ordered[middle]*(right-middle)
		// The window never shrinks, because only a larger one could improve the result.
		if below+above > int(k) {
			left++
		}
	}
	return len(nums) - left
}
