// Time: O(n log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Sliding Window, Coordinate Compression

import (
	"math"
	"slices"
	"sort"
)

func minInversionCount(nums []int, k int) int64 {
	values := slices.Clone(nums)
	slices.Sort(values)
	values = slices.Compact(values)
	ranks := make([]int, len(nums))
	for i, x := range nums {
		ranks[i] = sort.SearchInts(values, x) + 1
	}
	tree := make([]int, len(values)+1)
	add := func(i, x int) {
		for ; i < len(tree); i += i & -i {
			tree[i] += x
		}
	}
	atMost := func(i int) int {
		count := 0
		for ; i > 0; i &= i - 1 {
			count += tree[i]
		}
		return count
	}
	best, inversions := math.MaxInt, 0
	for i, rank := range ranks {
		if i >= k {
			leaving := ranks[i-k]
			inversions -= atMost(leaving - 1)
			add(leaving, -1)
		}
		inversions += min(i, k-1) - atMost(rank)
		add(rank, 1)
		if i >= k-1 {
			best = min(best, inversions)
		}
	}
	return int64(best)
}
