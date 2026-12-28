// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func countOperationsToEmptyArray(nums []int) int64 {
	n := len(nums)
	order := make([]int, n)
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return nums[a] - nums[b] })
	operations := n
	for i := 1; i < n; i++ {
		// Going back to the left costs one more pass over the numbers that remain.
		if order[i] < order[i-1] {
			operations += n - i
		}
	}
	return int64(operations)
}
