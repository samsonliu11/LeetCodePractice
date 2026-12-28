// Time: O(n^2)
// Space: O(n)
// Topic: Array, Dynamic Programming, Counting

import "math"

func minCost(nums []int, k int) int {
	n := len(nums)
	// best[i] is the cheapest split of nums[i:].
	best, count := make([]int, n+1), make([]int, n)
	for i := n - 1; i >= 0; i-- {
		clear(count)
		trimmed := 0
		best[i] = math.MaxInt
		for j := i; j < n; j++ {
			// The second copy brings the first one back in.
			switch count[nums[j]]++; count[nums[j]] {
			case 1:
			case 2:
				trimmed += 2
			default:
				trimmed++
			}
			best[i] = min(best[i], k+trimmed+best[j+1])
		}
	}
	return best[0]
}
