// Time: O(n^2)
// Space: O(n)
// Topic: Array, Geometry, Sorting

import (
	"cmp"
	"math"
	"slices"
)

func numberOfPairs(points [][]int) int {
	ordered := slices.Clone(points)
	slices.SortFunc(ordered, func(a, b []int) int {
		return cmp.Or(a[0]-b[0], b[1]-a[1])
	})
	count := 0
	for i, alice := range ordered {
		// Bob must rise above every earlier candidate, or that person stands inside the fence.
		highest := math.MinInt
		for _, bob := range ordered[i+1:] {
			if bob[1] <= alice[1] && bob[1] > highest {
				highest = bob[1]
				count++
			}
		}
	}
	return count
}
