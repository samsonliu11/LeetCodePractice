// Time: O(nk)
// Space: O(n + k)
// Topic: Array, Dynamic Programming, Greedy

import (
	"math"
	"slices"
)

func maximumScore(nums []int, k int) int64 {
	// Cutting right before or right after the maximum loses nothing: its part has the minimum on
	// one side only, and the rest of the part can join a neighbor.
	at := slices.Index(nums, slices.Max(nums))
	best := 0
	for _, start := range []int{at, at + 1} {
		row := append(slices.Clone(nums[start:]), nums[:start]...)
		// After j opened parts: all closed, or the last one waits for its maximum or minimum.
		closed, low, high := make([]int, k+1), make([]int, k+1), make([]int, k+1)
		for j := range low {
			low[j], high[j] = math.MinInt/2, math.MinInt/2
		}
		for _, x := range row {
			for j := k; j > 0; j-- {
				closed[j] = max(closed[j], low[j]+x, high[j]-x)
				low[j] = max(low[j], closed[j-1]-x)
				high[j] = max(high[j], closed[j-1]+x)
			}
		}
		best = max(best, slices.Max(closed))
	}
	return int64(best)
}
