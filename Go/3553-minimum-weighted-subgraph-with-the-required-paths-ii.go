// Time: O(n log n + q)
// Space: O(n log n)
// Topic: Tree, Lowest Common Ancestor, Sparse Table

import "math/bits"

func minimumWeight(edges [][]int, queries [][]int) []int {
	n := len(edges) + 1
	type link struct{ to, weight int }
	links := make([][]link, n)
	for _, e := range edges {
		links[e[0]] = append(links[e[0]], link{e[1], e[2]})
		links[e[1]] = append(links[e[1]], link{e[0], e[2]})
	}
	depth, parent, enter := make([]int, n), make([]int, n), make([]int, n)
	parent[0] = -1
	// lowest[k][i] is the smallest parent depth among 2^k consecutive preorder positions.
	lowest := [][]int{make([]int, n)}
	clock, stack := 0, []int{0}
	for len(stack) > 0 {
		v := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		enter[v] = clock
		if parent[v] >= 0 {
			lowest[0][clock] = depth[parent[v]]
		}
		clock++
		for _, l := range links[v] {
			if l.to != parent[v] {
				parent[l.to] = v
				depth[l.to] = depth[v] + l.weight
				stack = append(stack, l.to)
			}
		}
	}
	for width := 1; 2*width <= n; width *= 2 {
		below := lowest[len(lowest)-1]
		level := make([]int, n-2*width+1)
		for i := range level {
			level[i] = min(below[i], below[i+width])
		}
		lowest = append(lowest, level)
	}
	distance := func(a, b int) int {
		if a == b {
			return 0
		}
		low, high := min(enter[a], enter[b])+1, max(enter[a], enter[b])+1
		k := bits.Len(uint(high-low)) - 1
		meet := min(lowest[k][low], lowest[k][high-1<<k])
		return depth[a] + depth[b] - 2*meet
	}

	// The union of the three paths uses every edge exactly twice among pairwise distances.
	answer := make([]int, len(queries))
	for i, q := range queries {
		answer[i] = (distance(q[0], q[1]) + distance(q[0], q[2]) + distance(q[1], q[2])) / 2
	}
	return answer
}
