// Time: O(n + q log n)
// Space: O(n)
// Topic: Tree, Heavy-Light Decomposition, Binary Search

func findMedian(n int, edges [][]int, queries [][]int) []int {
	first, next := make([]int, n), make([]int, 2*len(edges))
	for v := range first {
		first[v] = -1
	}
	for i, e := range edges {
		next[2*i], first[e[0]] = first[e[0]], 2*i
		next[2*i+1], first[e[1]] = first[e[1]], 2*i+1
	}
	parent, depth, order := make([]int, n), make([]int, n), make([]int, 1, n)
	parent[0] = -1
	for i := 0; i < len(order); i++ {
		v := order[i]
		for e := first[v]; e >= 0; e = next[e] {
			if u := edges[e/2][1-e%2]; u != parent[v] {
				parent[u] = v
				depth[u] = depth[v] + edges[e/2][2]
				order = append(order, u)
			}
		}
	}
	size, heavy := make([]int, n), make([]int, n)
	for v := range heavy {
		heavy[v] = -1
	}
	for i := n - 1; i > 0; i-- {
		v := order[i]
		size[v]++
		p := parent[v]
		size[p] += size[v]
		if heavy[p] < 0 || size[v] > size[heavy[p]] {
			heavy[p] = v
		}
	}
	// Heavy chains occupy consecutive slots from top to bottom.
	head, slot, chain := make([]int, n), make([]int, n), make([]int, 0, n)
	for _, v := range order {
		if v == 0 || heavy[parent[v]] != v {
			for u := v; u >= 0; u = heavy[u] {
				head[u], slot[u] = v, len(chain)
				chain = append(chain, u)
			}
		}
	}
	meet := func(a, b int) int {
		for head[a] != head[b] {
			if depth[head[a]] < depth[head[b]] {
				a, b = b, a
			}
			a = parent[head[a]]
		}
		if depth[a] < depth[b] {
			return a
		}
		return b
	}
	// highest returns the topmost ancestor of v with 2 * depth >= bound; v itself must qualify.
	highest := func(v, bound int) int {
		for head[v] != 0 && 2*depth[parent[head[v]]] >= bound {
			v = parent[head[v]]
		}
		low, high := slot[head[v]], slot[v]
		for low < high {
			middle := (low + high) / 2
			if 2*depth[chain[middle]] >= bound {
				high = middle
			} else {
				low = middle + 1
			}
		}
		return chain[low]
	}

	answer := make([]int, len(queries))
	for i, q := range queries {
		u, v := q[0], q[1]
		top := meet(u, v)
		total := depth[u] + depth[v] - 2*depth[top]
		switch {
		case total == 0:
			answer[i] = u
		case 2*(depth[u]-depth[top]) >= total:
			// The median is the parent of the last node that is still too close to u.
			answer[i] = parent[highest(u, 2*depth[u]-total+1)]
		default:
			answer[i] = highest(v, total-2*depth[u]+4*depth[top])
		}
	}
	return answer
}
