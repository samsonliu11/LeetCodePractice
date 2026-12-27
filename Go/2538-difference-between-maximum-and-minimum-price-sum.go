// Time: O(n)
// Space: O(n)
// Topic: Tree, Dynamic Programming, Depth-First Search

func maxOutput(n int, edges [][]int, price []int) int64 {
	adjacent := make([][]int, n)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	// The cost is a path sum without one of its endpoints. For downward paths from v, full
	// includes the far endpoint and trimmed excludes it.
	best := 0
	var visit func(v, from int) (int, int)
	visit = func(v, from int) (int, int) {
		full, trimmed := price[v], 0
		for _, u := range adjacent[v] {
			if u == from {
				continue
			}
			f, s := visit(u, v)
			best = max(best, full+s, trimmed+f)
			full = max(full, f+price[v])
			trimmed = max(trimmed, s+price[v])
		}
		return full, trimmed
	}
	visit(0, -1)
	return int64(best)
}
