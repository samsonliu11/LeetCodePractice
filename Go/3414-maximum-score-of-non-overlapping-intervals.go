// Time: O(n log n)
// Space: O(n)
// Topic: Array, Dynamic Programming, Binary Search, Sorting

import (
	"math"
	"slices"
)

func maximumWeight(intervals [][]int) []int {
	const chosen, unused = 4, math.MaxInt32
	type choice struct {
		weight int
		ids    [chosen]int32
	}
	n := len(intervals)
	order := make([]int, n)
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return intervals[a][1] - intervals[b][1] })
	// before[i] counts the intervals that end left of the i-th one.
	before := make([]int, n)
	for i, id := range order {
		before[i], _ = slices.BinarySearchFunc(order[:i], intervals[id][0], func(other, start int) int {
			return intervals[other][1] - start
		})
	}
	empty := choice{ids: [chosen]int32{unused, unused, unused, unused}}
	best, next := make([]choice, n+1), make([]choice, n+1)
	for i := range best {
		best[i], next[i] = empty, empty
	}
	for range chosen {
		for i, id := range order {
			// Weights are positive, so equally heavy sets are never prefixes of each other and
			// their order survives the insertion of another index.
			with := best[before[i]]
			with.weight += intervals[id][2]
			at := chosen - 1
			for ; at > 0 && with.ids[at-1] > int32(id); at-- {
				with.ids[at] = with.ids[at-1]
			}
			with.ids[at] = int32(id)
			next[i+1] = next[i]
			if with.weight > next[i].weight || with.weight == next[i].weight &&
				slices.Compare(with.ids[:], next[i].ids[:]) < 0 {
				next[i+1] = with
			}
		}
		best, next = next, best
	}
	var answer []int
	for _, id := range best[n].ids {
		if id != unused {
			answer = append(answer, int(id))
		}
	}
	return answer
}
