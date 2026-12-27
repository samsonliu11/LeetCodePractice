// Time: O((n + q) * log(nq))
// Space: O(n + q)
// Topic: Union-Find, Sorting, Binary Search, Offline Queries

import (
	"slices"
	"sort"
)

func closestRoom(rooms [][]int, queries [][]int) []int {
	n := len(rooms)
	byID := slices.Clone(rooms)
	slices.SortFunc(byID, func(a, b []int) int { return a[0] - b[0] })
	bySize, order := make([]int, n), make([]int, len(queries))
	for i := range bySize {
		bySize[i] = i
	}
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(bySize, func(a, b int) int { return byID[a][1] - byID[b][1] })
	slices.SortFunc(order, func(a, b int) int { return queries[a][1] - queries[b][1] })

	// Positions are shifted by one; 0 and n+1 are sentinels. A removed room links to its neighbor.
	left, right := make([]int, n+2), make([]int, n+2)
	for i := range left {
		left[i], right[i] = i, i
	}
	find := func(link []int, i int) int {
		for link[i] != i {
			link[i] = link[link[i]]
			i = link[i]
		}
		return i
	}
	answer := make([]int, len(queries))
	removed := 0
	for _, i := range order {
		preferred, size := queries[i][0], queries[i][1]
		for ; removed < n && byID[bySize[removed]][1] < size; removed++ {
			at := bySize[removed] + 1
			left[at], right[at] = at-1, at+1
		}
		at := sort.Search(n, func(j int) bool { return byID[j][0] >= preferred }) + 1
		below, above := find(left, at-1), find(right, at)
		answer[i] = -1
		if below > 0 {
			answer[i] = byID[below-1][0]
		}
		if above <= n && (below == 0 || byID[above-1][0]-preferred < preferred-answer[i]) {
			answer[i] = byID[above-1][0]
		}
	}
	return answer
}
