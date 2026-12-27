// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Union-Find, Number Theory

func countPaths(n int, edges [][]int) int64 {
	composite := make([]bool, n+1)
	composite[1] = true
	for p := 2; p*p <= n; p++ {
		if !composite[p] {
			for m := p * p; m <= n; m += p {
				composite[m] = true
			}
		}
	}
	parent, size := make([]int, n+1), make([]int, n+1)
	for v := range parent {
		parent[v], size[v] = v, 1
	}
	find := func(v int) int {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	for _, e := range edges {
		if composite[e[0]] && composite[e[1]] {
			a, b := find(e[0]), find(e[1])
			parent[a] = b
			size[b] += size[a]
		}
	}
	// reach[p] counts the start points already joined to the prime p, including p itself.
	reach := make([]int, n+1)
	paths := 0
	for _, e := range edges {
		p, v := e[0], e[1]
		if composite[p] {
			p, v = v, p
		}
		if !composite[p] && composite[v] {
			region := size[find(v)]
			paths += (reach[p] + 1) * region
			reach[p] += region
		}
	}
	return int64(paths)
}
