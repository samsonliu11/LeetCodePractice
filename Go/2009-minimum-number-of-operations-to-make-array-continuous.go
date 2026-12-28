// Time: O(n log n)
// Space: O(n)
// Topic: Array, Sorting, Sliding Window

import "slices"

func minOperations(nums []int) int {
	distinct := slices.Clone(nums)
	slices.Sort(distinct)
	distinct = slices.Compact(distinct)
	// Keep the values of one window of len(nums) consecutive integers.
	left := 0
	for _, x := range distinct {
		// The window never shrinks, because only a larger one could improve the result.
		if distinct[left] <= x-len(nums) {
			left++
		}
	}
	return len(nums) - (len(distinct) - left)
}
