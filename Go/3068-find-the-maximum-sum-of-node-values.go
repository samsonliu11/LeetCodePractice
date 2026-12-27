// Time: O(n)
// Space: O(1)
// Topic: Greedy, Bit Manipulation, Tree

import "math"

func maximumValueSum(nums []int, k int, edges [][]int) int64 {
	// Operations along a path flip exactly its two ends, so any even set of nodes can be flipped.
	total, flips, penalty := 0, 0, math.MaxInt
	for _, x := range nums {
		flipped := x ^ k
		total += max(x, flipped)
		if flipped > x {
			flips++
		}
		penalty = min(penalty, max(x-flipped, flipped-x))
	}
	if flips%2 == 1 {
		total -= penalty
	}
	return int64(total)
}
