// Time: O(n + m log m)
// Space: O(n + m)
// Topic: Union-Find, Sorting, Graph

import "slices"

func findAllPeople(n int, meetings [][]int, firstPerson int) []int {
	order := slices.Clone(meetings)
	slices.SortFunc(order, func(a, b []int) int { return a[2] - b[2] })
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
	parent[firstPerson] = 0
	for start := 0; start < len(order); {
		end := start
		for ; end < len(order) && order[end][2] == order[start][2]; end++ {
			parent[find(order[end][0])] = find(order[end][1])
		}
		// Groups formed at this moment dissolve unless they hold the secret.
		for _, m := range order[start:end] {
			for _, v := range m[:2] {
				if find(v) != find(0) {
					parent[v] = v
				}
			}
		}
		start = end
	}
	var informed []int
	for v := range n {
		if find(v) == find(0) {
			informed = append(informed, v)
		}
	}
	return informed
}
