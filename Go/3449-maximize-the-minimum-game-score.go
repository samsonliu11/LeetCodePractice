// Time: O(n log(m * P)), where P is the first value
// Space: O(1)
// Topic: Binary Search, Greedy, Array

import "sort"

func maxScore(points []int, m int) int64 {
	reachable := func(goal int) bool {
		moves, visits := 0, 0
		for i, p := range points {
			missing := (goal+p-1)/p - visits
			if missing > 0 {
				// Arrive once and gain the other visits by stepping to the next index and back.
				moves += 2*missing - 1
				visits = missing - 1
			} else {
				if i < len(points)-1 {
					moves++
				}
				visits = 0
			}
			if moves > m {
				return false
			}
		}
		return true
	}
	limit := m * points[0]
	return int64(sort.Search(limit, func(x int) bool { return !reachable(x + 1) }))
}
