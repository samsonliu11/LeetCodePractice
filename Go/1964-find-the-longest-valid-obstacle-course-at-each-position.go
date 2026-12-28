// Time: O(n log n)
// Space: O(n)
// Topic: Array, Binary Search, Longest Increasing Subsequence

import "sort"

func longestObstacleCourseAtEachPosition(obstacles []int) []int {
	result := make([]int, len(obstacles))
	// ends[k] is the lowest end of a course with k+1 obstacles.
	ends := make([]int, 0, len(obstacles))
	for i, height := range obstacles {
		// Equal heights may follow each other, so search behind them.
		at := sort.SearchInts(ends, height+1)
		if at == len(ends) {
			ends = append(ends, height)
		} else {
			ends[at] = height
		}
		result[i] = at + 1
	}
	return result
}
