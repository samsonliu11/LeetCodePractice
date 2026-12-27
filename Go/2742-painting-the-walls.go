// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Knapsack

import "math"

func paintWalls(cost []int, time []int) int {
	n := len(cost)
	// Paying for wall i covers it and lets the free painter finish time[i] more walls.
	least := make([]int, n+1)
	for walls := 1; walls <= n; walls++ {
		least[walls] = math.MaxInt / 2
	}
	for i := range cost {
		for walls := n; walls > 0; walls-- {
			least[walls] = min(least[walls], least[max(0, walls-time[i]-1)]+cost[i])
		}
	}
	return least[n]
}
