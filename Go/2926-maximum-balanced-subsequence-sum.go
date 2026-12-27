// Time: O(n log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Dynamic Programming, Coordinate Compression

import (
	"math"
	"slices"
	"sort"
)

func maxBalancedSubsequenceSum(nums []int) int64 {
	// The condition is that nums[i]-i never decreases along the subsequence.
	keys := make([]int, len(nums))
	for i, x := range nums {
		keys[i] = x - i
	}
	slices.Sort(keys)
	keys = slices.Compact(keys)
	// Prefix maxima of the best sums, where 0 stands for starting a new subsequence.
	tree := make([]int, len(keys)+1)
	best := math.MinInt
	for i, x := range nums {
		rank := sort.SearchInts(keys, x-i) + 1
		sum := 0
		for j := rank; j > 0; j &= j - 1 {
			sum = max(sum, tree[j])
		}
		sum += x
		best = max(best, sum)
		for j := rank; j < len(tree); j += j & -j {
			tree[j] = max(tree[j], sum)
		}
	}
	return int64(best)
}
