// Time: O(n)
// Space: O(1)
// Topic: Array, Greedy, Math

import "math"

func maxValueAfterReverse(nums []int) int {
	distance := func(a, b int) int { return max(a-b, b-a) }
	n := len(nums)
	total, gain := 0, 0
	// Two edges as intervals: reversing between them gains twice the gap that separates them.
	highestLow, lowestHigh := math.MinInt, math.MaxInt
	for i := 1; i < n; i++ {
		a, b := nums[i-1], nums[i]
		total += distance(a, b)
		// Reversing a prefix or a suffix replaces a single edge.
		gain = max(gain, distance(nums[0], b)-distance(a, b), distance(a, nums[n-1])-distance(a, b))
		highestLow = max(highestLow, min(a, b))
		lowestHigh = min(lowestHigh, max(a, b))
	}
	return total + max(gain, 2*(highestLow-lowestHigh))
}
