// Time: O(n)
// Space: O(1)
// Topic: Geometry, Math, Greedy

import "math"

func minimumDistance(points [][]int) int {
	// The largest distance is the larger spread of x+y and x-y. farthest returns it without one
	// point, together with the four points that define the spreads.
	farthest := func(skipped int) (int, [4]int) {
		var ends [4]int
		values := [4]int{math.MinInt, math.MinInt, math.MinInt, math.MinInt}
		for i, p := range points {
			if i == skipped {
				continue
			}
			for j, value := range [4]int{p[0] + p[1], -p[0] - p[1], p[0] - p[1], p[1] - p[0]} {
				if value > values[j] {
					values[j], ends[j] = value, i
				}
			}
		}
		return max(values[0]+values[1], values[2]+values[3]), ends
	}
	// Removing any other point leaves the maximum unchanged.
	best, ends := farthest(-1)
	for _, i := range ends {
		distance, _ := farthest(i)
		best = min(best, distance)
	}
	return best
}
