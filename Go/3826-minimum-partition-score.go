// Time: O(k * n log n)
// Space: O(n)
// Topic: Dynamic Programming, Divide and Conquer, Prefix Sum

import "math"

func minPartitionScore(nums []int, k int) int64 {
	n := len(nums)
	prefix := make([]int, n+1)
	for i, x := range nums {
		prefix[i+1] = prefix[i] + x
	}
	cost := func(i, j int) int {
		sum := prefix[j] - prefix[i]
		return sum * (sum + 1) / 2
	}
	best, next := make([]int, n+1), make([]int, n+1)
	for j := 1; j <= n; j++ {
		best[j] = cost(0, j)
	}
	// The cost is convex in the sum, so the optimal last cut never moves left as j grows.
	var solve func(parts, low, high, from, to int)
	solve = func(parts, low, high, from, to int) {
		if low > high {
			return
		}
		j := (low + high) / 2
		next[j] = math.MaxInt
		cut := from
		for i := max(from, parts-1); i <= min(to, j-1); i++ {
			if value := best[i] + cost(i, j); value < next[j] {
				next[j], cut = value, i
			}
		}
		solve(parts, low, j-1, from, cut)
		solve(parts, j+1, high, cut, to)
	}
	for parts := 2; parts <= k; parts++ {
		solve(parts, parts, n, parts-1, n-1)
		best, next = next, best
	}
	return int64(best[n])
}
