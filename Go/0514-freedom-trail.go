// Time: O(rk), r = ring.length, k = key.length
// Space: O(r)
// Topic: String, Dynamic Programming

import (
	"math"
	"slices"
)

func findRotateSteps(ring string, key string) int {
	const unreachable = math.MaxInt / 2
	n := len(ring)
	cost := make([]int, n)
	for i := range cost {
		cost[i] = min(i, n-i)
	}
	for k := range len(key) {
		if k > 0 {
			// Two laps in each direction spread every cost around the circle.
			for i := 1; i < 2*n; i++ {
				cost[i%n] = min(cost[i%n], cost[i-1-(i-1)/n*n]+1)
			}
			for i := 2*n - 2; i >= 0; i-- {
				cost[i%n] = min(cost[i%n], cost[(i+1)%n]+1)
			}
		}
		for i := range cost {
			if ring[i] != key[k] {
				cost[i] = unreachable
			}
		}
	}
	return slices.Min(cost) + len(key)
}
