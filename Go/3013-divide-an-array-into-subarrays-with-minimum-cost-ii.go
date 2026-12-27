// Time: O(n log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Sliding Window, Greedy

import (
	"math"
	"math/bits"
	"slices"
)

func minimumCost(nums []int, k int, dist int) int64 {
	n := len(nums)
	order := make([]int, n)
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return nums[a] - nums[b] })
	rank := make([]int, n)
	for i, at := range order {
		rank[at] = i + 1
	}
	count, sum := make([]int, n+1), make([]int, n+1)
	update := func(at, sign int) {
		for i := rank[at]; i <= n; i += i & -i {
			count[i] += sign
			sum[i] += sign * nums[at]
		}
	}
	// smallest adds up the k-1 smallest values in the window by descending the tree.
	smallest := func() int {
		need, at, total := k-1, 0, 0
		for step := 1 << (bits.Len(uint(n)) - 1); step > 0; step /= 2 {
			if at+step <= n && count[at+step] <= need {
				at += step
				need -= count[at]
				total += sum[at]
			}
		}
		return total
	}
	// The other k-1 subarrays start inside some window of dist+1 indices.
	best := math.MaxInt
	for i := 1; i < n; i++ {
		update(i, 1)
		if i > dist {
			best = min(best, smallest())
			update(i-dist, -1)
		}
	}
	return int64(nums[0] + best)
}
