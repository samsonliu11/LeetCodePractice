// Time: O(q * (r + log n))
// Space: O(n)
// Topic: Union-Find, Graph

func friendRequests(n int, restrictions [][]int, requests [][]int) []bool {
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
	result := make([]bool, len(requests))
	for i, request := range requests {
		a, b := find(request[0]), find(request[1])
		allowed := true
		for _, pair := range restrictions {
			x, y := find(pair[0]), find(pair[1])
			if x == a && y == b || x == b && y == a {
				allowed = false
				break
			}
		}
		if allowed {
			parent[a] = b
			result[i] = true
		}
	}
	return result
}
