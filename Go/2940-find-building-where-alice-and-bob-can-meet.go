// Time: O(n + q log n)
// Space: O(n + q)
// Topic: Monotonic Stack, Binary Search, Offline Queries

import "sort"

func leftmostBuildingQueries(heights []int, queries [][]int) []int {
	answer := make([]int, len(queries))
	pending := make([][]int, len(heights))
	for i, query := range queries {
		left, right := min(query[0], query[1]), max(query[0], query[1])
		if left == right || heights[left] < heights[right] {
			answer[i] = right
		} else {
			pending[right] = append(pending[right], i)
		}
	}
	// The stack lists the successive record heights right of the current building, lowest on top.
	var stack []int
	for right := len(heights) - 1; right >= 0; right-- {
		for _, i := range pending[right] {
			// Only the taller building at the left end matters for a later meeting point.
			needed := heights[min(queries[i][0], queries[i][1])]
			higher := sort.Search(len(stack), func(j int) bool { return heights[stack[j]] <= needed })
			if higher == 0 {
				answer[i] = -1
			} else {
				answer[i] = stack[higher-1]
			}
		}
		for len(stack) > 0 && heights[stack[len(stack)-1]] <= heights[right] {
			stack = stack[:len(stack)-1]
		}
		stack = append(stack, right)
	}
	return answer
}
