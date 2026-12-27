// Time: O((n + e + q) * log n)
// Space: O(n)
// Topic: Union-Find, Bit Manipulation

func minimumCost(n int, edges [][]int, query [][]int) []int {
	parent := make([]int, n)
	for v := range parent {
		parent[v] = v
	}
	find := func(v int) int {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	for _, e := range edges {
		parent[find(e[0])] = find(e[1])
	}
	// A walk may cover every edge of its component, and more edges never raise the AND.
	cost := make([]int, n)
	for v := range cost {
		cost[v] = -1
	}
	for _, e := range edges {
		cost[find(e[0])] &= e[2]
	}
	answer := make([]int, len(query))
	for i, q := range query {
		answer[i] = -1
		if root := find(q[0]); root == find(q[1]) {
			answer[i] = cost[root]
		}
	}
	return answer
}
