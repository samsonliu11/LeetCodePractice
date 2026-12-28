// Time: O(n log n + nd)
// Space: O(n)
// Topic: Array, Dynamic Programming, Sorting

import "slices"

func maxJumps(arr []int, d int) int {
	order := make([]int, len(arr))
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return arr[a] - arr[b] })
	// Jumps only go down, so lower indices are finished first.
	visits := make([]int, len(arr))
	best := 0
	for _, i := range order {
		longest := 0
		for j := i + 1; j < len(arr) && j <= i+d && arr[j] < arr[i]; j++ {
			longest = max(longest, visits[j])
		}
		for j := i - 1; j >= 0 && j >= i-d && arr[j] < arr[i]; j-- {
			longest = max(longest, visits[j])
		}
		visits[i] = longest + 1
		best = max(best, visits[i])
	}
	return best
}
