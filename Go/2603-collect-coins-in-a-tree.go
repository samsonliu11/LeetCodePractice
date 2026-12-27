// Time: O(n)
// Space: O(n)
// Topic: Tree, Topological Sort

func collectTheCoins(coins []int, edges [][]int) int {
	n := len(coins)
	adjacent, degree := make([][]int, n), make([]int, n)
	for _, e := range edges {
		for side := range 2 {
			adjacent[e[side]] = append(adjacent[e[side]], e[1-side])
			degree[e[side]]++
		}
	}
	left := n - 1
	var leaves []int
	// strip removes a leaf together with its edge and reports a neighbor that became a leaf.
	strip := func(v int) int {
		degree[v] = 0
		for _, u := range adjacent[v] {
			if degree[u] > 0 {
				left--
				if degree[u]--; degree[u] == 1 {
					return u
				}
			}
		}
		return -1
	}
	// Leaves without coins never matter.
	for v := range n {
		for u := v; u >= 0 && degree[u] == 1 && coins[u] == 0; {
			u = strip(u)
		}
	}
	// Coins are reachable from two edges away, so the outer two layers need no visit.
	for v, d := range degree {
		if d == 1 {
			leaves = append(leaves, v)
		}
	}
	for range 2 {
		var next []int
		for _, v := range leaves {
			if degree[v] == 1 {
				if u := strip(v); u >= 0 {
					next = append(next, u)
				}
			}
		}
		leaves = next
	}
	return 2 * left
}
