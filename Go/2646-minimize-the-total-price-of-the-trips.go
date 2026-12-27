// Time: O(n * t), where t is the number of trips
// Space: O(n)
// Topic: Tree, Dynamic Programming, Depth-First Search

func minimumTotalPrice(n int, edges [][]int, price []int, trips [][]int) int {
	adjacent := make([][]int, n)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	parent, depth := make([]int, n), make([]int, n)
	order := []int{0}
	parent[0] = -1
	for i := 0; i < len(order); i++ {
		v := order[i]
		for _, u := range adjacent[v] {
			if u != parent[v] {
				parent[u], depth[u] = v, depth[v]+1
				order = append(order, u)
			}
		}
	}
	visits := make([]int, n)
	for _, trip := range trips {
		a, b := trip[0], trip[1]
		for a != b {
			if depth[a] < depth[b] {
				a, b = b, a
			}
			visits[a]++
			a = parent[a]
		}
		visits[a]++
	}
	// Choose an independent set with the largest saving.
	halved, kept := make([]int, n), make([]int, n)
	total := 0
	for i := n - 1; i >= 0; i-- {
		v := order[i]
		total += price[v] * visits[v]
		halved[v] += price[v] / 2 * visits[v]
		if p := parent[v]; p >= 0 {
			halved[p] += kept[v]
			kept[p] += max(halved[v], kept[v])
		}
	}
	return total - max(halved[0], kept[0])
}
