// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Sorting, Intervals

import (
	"cmp"
	"slices"
)

func intersectionSizeTwo(intervals [][]int) int {
	order := slices.Clone(intervals)
	slices.SortFunc(order, func(a, b []int) int { return cmp.Or(a[1]-b[1], b[0]-a[0]) })
	// first < second are the two largest chosen points; new points go as far right as possible.
	first, second, size := -1, -1, 0
	for _, interval := range order {
		start, end := interval[0], interval[1]
		switch {
		case start > second:
			first, second = end-1, end
			size += 2
		case start > first:
			first, second = second, end
			size++
		}
	}
	return size
}
