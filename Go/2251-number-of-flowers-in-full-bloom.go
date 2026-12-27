// Time: O((n + q) * log n)
// Space: O(n)
// Topic: Binary Search, Sorting

import (
	"slices"
	"sort"
)

func fullBloomFlowers(flowers [][]int, people []int) []int {
	starts, ends := make([]int, len(flowers)), make([]int, len(flowers))
	for i, f := range flowers {
		starts[i], ends[i] = f[0], f[1]
	}
	slices.Sort(starts)
	slices.Sort(ends)
	answer := make([]int, len(people))
	for i, now := range people {
		answer[i] = sort.SearchInts(starts, now+1) - sort.SearchInts(ends, now)
	}
	return answer
}
