// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Union-Find, Sorting

import "slices"

func numberOfGoodPaths(vals []int, edges [][]int) int {
	n := len(vals)
	parent, count := make([]int, n), make([]int, n)
	for v := range parent {
		parent[v], count[v] = v, 1
	}
	find := func(v int) int {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	order := slices.Clone(edges)
	slices.SortFunc(order, func(a, b []int) int {
		return max(vals[a[0]], vals[a[1]]) - max(vals[b[0]], vals[b[1]])
	})
	// Each root carries its component's largest value and how often that value occurs.
	paths := n
	for _, e := range order {
		a, b := find(e[0]), find(e[1])
		if vals[a] < vals[b] {
			a, b = b, a
		}
		if vals[a] == vals[b] {
			paths += count[a] * count[b]
			count[a] += count[b]
		}
		parent[b] = a
	}
	return paths
}
