// Time: O(k * (mn + v)), v = max(grid)
// Space: O(n + v)
// Topic: Matrix, Dynamic Programming

func minCost(grid [][]int, k int) int {
	const inf = 1 << 60
	n := len(grid[0])
	limit := 0
	for _, row := range grid {
		for _, x := range row {
			limit = max(limit, x)
		}
	}
	// into[v] is the cheapest teleport into any cell of value v, seen[v] the cheapest way to stand
	// on such a cell in this round.
	into, seen := make([]int, limit+2), make([]int, limit+2)
	for i := range into {
		into[i] = inf
	}
	cost := make([]int, n)
	for used := 0; ; used++ {
		for i := range seen {
			seen[i] = inf
		}
		for j := range cost {
			cost[j] = inf
		}
		for i, row := range grid {
			for j, x := range row {
				best := cost[j]
				if j > 0 {
					best = min(best, cost[j-1])
				}
				best = min(best+x, into[x])
				if i+j == 0 {
					best = 0
				}
				cost[j] = best
				seen[x] = min(seen[x], best)
			}
		}
		if used == k {
			return cost[n-1]
		}
		// Teleports lead to equal or smaller values.
		for v := limit; v >= 0; v-- {
			seen[v] = min(seen[v], seen[v+1])
			into[v] = min(into[v], seen[v])
		}
	}
}
