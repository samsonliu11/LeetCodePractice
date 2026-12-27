// Time: O(n log n + q)
// Space: O(n)
// Topic: Union-Find, Number Theory

func areConnected(n int, threshold int, queries [][]int) []bool {
	parent := make([]int, n+1)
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
	// Every multiple of a divisor above the threshold joins that divisor.
	for z := threshold + 1; z <= n; z++ {
		for multiple := 2 * z; multiple <= n; multiple += z {
			parent[find(multiple)] = find(z)
		}
	}
	answer := make([]bool, len(queries))
	for i, q := range queries {
		answer[i] = find(q[0]) == find(q[1])
	}
	return answer
}
