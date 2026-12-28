// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func minCost(nums []int, cost []int) int64 {
	order := make([]int, len(nums))
	total := 0
	for i := range order {
		order[i] = i
		total += cost[i]
	}
	slices.SortFunc(order, func(a, b int) int { return nums[a] - nums[b] })
	// The weighted median minimizes the weighted sum of distances.
	median, seen := 0, 0
	for _, i := range order {
		if seen += cost[i]; 2*seen >= total {
			median = nums[i]
			break
		}
	}
	sum := 0
	for i, x := range nums {
		sum += max(x-median, median-x) * cost[i]
	}
	return int64(sum)
}
