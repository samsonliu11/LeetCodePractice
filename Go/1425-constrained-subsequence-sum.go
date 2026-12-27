// Time: O(n)
// Space: O(k)
// Topic: Dynamic Programming, Monotonic Queue, Sliding Window

import "math"

func constrainedSubsetSum(nums []int, k int) int {
	type entry struct{ index, sum int }
	best := math.MinInt
	// The queue keeps positive sums of subsequences ending in the last k places, decreasing.
	var queue []entry
	for i, x := range nums {
		if len(queue) > 0 && queue[0].index < i-k {
			queue = queue[1:]
		}
		if len(queue) > 0 {
			x += queue[0].sum
		}
		best = max(best, x)
		for len(queue) > 0 && queue[len(queue)-1].sum <= x {
			queue = queue[:len(queue)-1]
		}
		if x > 0 {
			queue = append(queue, entry{i, x})
		}
	}
	return best
}
