// Time: O((n + q) log n), q = queries.length
// Space: O(n)
// Topic: Tree, Lowest Common Ancestor, Heavy-Light Decomposition, Math

func assignEdgeWeights(edges [][]int, queries [][]int) []int {
	const mod = 1_000_000_007
	n := len(edges) + 1
	neighbors := make([][]int, n+1)
	for _, edge := range edges {
		neighbors[edge[0]] = append(neighbors[edge[0]], edge[1])
		neighbors[edge[1]] = append(neighbors[edge[1]], edge[0])
	}
	parent, depth, order := make([]int, n+1), make([]int, n+1), make([]int, 1, n)
	order[0] = 1
	for i := 0; i < len(order); i++ {
		for _, next := range neighbors[order[i]] {
			if next != parent[order[i]] {
				parent[next], depth[next] = order[i], depth[order[i]]+1
				order = append(order, next)
			}
		}
	}
	size, heavy := make([]int, n+1), make([]int, n+1)
	for i := n - 1; i >= 0; i-- {
		v := order[i]
		size[v]++
		size[parent[v]] += size[v]
		if size[v] > size[heavy[parent[v]]] || heavy[parent[v]] == 0 {
			heavy[parent[v]] = v
		}
	}
	// top[v] is the highest node of the heavy path through v.
	top := make([]int, n+1)
	for _, v := range order {
		top[v] = v
		if v != 1 && heavy[parent[v]] == v {
			top[v] = top[parent[v]]
		}
	}
	power := make([]int, n)
	power[0] = 1
	for i := 1; i < n; i++ {
		power[i] = power[i-1] * 2 % mod
	}
	result := make([]int, len(queries))
	for i, query := range queries {
		u, v := query[0], query[1]
		if u == v {
			continue
		}
		length := depth[u] + depth[v]
		for top[u] != top[v] {
			if depth[top[u]] < depth[top[v]] {
				u, v = v, u
			}
			u = parent[top[u]]
		}
		length -= 2 * min(depth[u], depth[v])
		// All edges but one are free, the last one fixes the parity.
		result[i] = power[length-1]
	}
	return result
}
