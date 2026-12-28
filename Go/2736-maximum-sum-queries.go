// Time: O((n + q) log n + q log q)
// Space: O(n + q)
// Topic: Array, Monotonic Stack, Binary Search, Offline Queries

import "slices"

func maximumSumQueries(nums1 []int, nums2 []int, queries [][]int) []int {
	points, order := make([]int, len(nums1)), make([]int, len(queries))
	for i := range points {
		points[i] = i
	}
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(points, func(a, b int) int { return nums1[b] - nums1[a] })
	slices.SortFunc(order, func(a, b int) int { return queries[b][0] - queries[a][0] })

	// Among points with enough x, keep those not beaten in both y and sum: y rises, sum falls.
	type point struct{ y, sum int }
	var stack []point
	answer := make([]int, len(queries))
	next := 0
	for _, q := range order {
		for next < len(points) && nums1[points[next]] >= queries[q][0] {
			i := points[next]
			next++
			y, sum := nums2[i], nums1[i]+nums2[i]
			if len(stack) > 0 && stack[len(stack)-1].y >= y {
				// The earlier point has at least the same x as well.
				continue
			}
			for len(stack) > 0 && stack[len(stack)-1].sum <= sum {
				stack = stack[:len(stack)-1]
			}
			stack = append(stack, point{y, sum})
		}
		at, _ := slices.BinarySearchFunc(stack, queries[q][1], func(p point, y int) int { return p.y - y })
		answer[q] = -1
		if at < len(stack) {
			answer[q] = stack[at].sum
		}
	}
	return answer
}
