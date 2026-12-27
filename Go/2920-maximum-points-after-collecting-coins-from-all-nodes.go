// Time: O(n log C), where C is the largest coin count
// Space: O(n log C)
// Topic: Tree, Dynamic Programming, Depth-First Search

func maximumPoints(edges [][]int, coins []int, k int) int {
	const levels = 15 // 10^4 < 2^14, so further halvings leave nothing.
	adjacent := make([][]int, len(coins))
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	// The result at index h is the best total of the subtree after h halvings above it.
	var collect func(v, from int) [levels]int
	collect = func(v, from int) [levels]int {
		var below [levels]int
		for _, u := range adjacent[v] {
			if u != from {
				for h, points := range collect(u, v) {
					below[h] += points
				}
			}
		}
		var best [levels]int
		for h := range best {
			value := coins[v] >> h
			best[h] = max(value-k+below[h], value/2+below[min(h+1, levels-1)])
		}
		return best
	}
	return collect(0, -1)[0]
}
