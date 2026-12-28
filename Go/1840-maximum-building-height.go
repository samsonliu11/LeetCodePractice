// Time: O(r log r), r = restrictions.length
// Space: O(r)
// Topic: Array, Greedy, Sorting

import "slices"

func maxBuilding(n int, restrictions [][]int) int {
	type limit struct{ id, height int }
	limits := make([]limit, 1, len(restrictions)+2)
	limits[0] = limit{1, 0}
	for _, r := range restrictions {
		limits = append(limits, limit{r[0], r[1]})
	}
	limits = append(limits, limit{n, n - 1})
	slices.SortFunc(limits, func(a, b limit) int { return a.id - b.id })
	// Tighten every limit by what can be reached from both sides.
	for i := 1; i < len(limits); i++ {
		reach := limits[i-1].height + limits[i].id - limits[i-1].id
		limits[i].height = min(limits[i].height, reach)
	}
	best := 0
	for i := len(limits) - 2; i >= 0; i-- {
		next := limits[i+1]
		gap := next.id - limits[i].id
		limits[i].height = min(limits[i].height, next.height+gap)
		// The slopes from both ends meet at the peak in between.
		best = max(best, (limits[i].height+next.height+gap)/2)
	}
	return best
}
