// Time: O(n log n + w log w), n = robots.length, w = walls.length
// Space: O(n + w)
// Topic: Array, Sorting, Binary Search, Dynamic Programming

import (
	"slices"
	"sort"
)

func maxWalls(robots []int, distance []int, walls []int) int {
	order := make([]int, len(robots))
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return robots[a] - robots[b] })
	ordered := slices.Clone(walls)
	slices.Sort(ordered)
	// between counts the walls at positions low to high.
	between := func(low, high int) int {
		if low > high {
			return 0
		}
		return sort.SearchInts(ordered, high+1) - sort.SearchInts(ordered, low)
	}
	first := order[0]
	// The best totals if the last robot fires left or right; its right side is still open.
	left, right := between(robots[first]-distance[first], robots[first]), between(robots[first], robots[first])
	for i := 1; i < len(order); i++ {
		a, b := order[i-1], order[i]
		from, to := robots[a]+1, robots[b]-1
		own := between(robots[b], robots[b])
		byLeft := between(from, min(to, robots[a]+distance[a]))
		byRight := between(max(from, robots[b]-distance[b]), to)
		// If both bullets fly into this gap, they overlap only when they cover all of it.
		both := min(byLeft+byRight, between(from, to))
		left, right = max(left+byRight, right+both)+own, max(left, right+byLeft)+own
	}
	last := order[len(order)-1]
	return max(left, right+between(robots[last]+1, robots[last]+distance[last]))
}
