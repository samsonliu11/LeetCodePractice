// Time: O((n + e) * alpha(n))
// Space: O(n)
// Topic: Graph, Union-Find, Bit Manipulation

func numberOfEdgesAdded(n int, edges [][]int) int {
	parent, parity := make([]int32, n), make([]int8, n)
	size := make([]int32, n)
	for i := range parent {
		parent[i], size[i] = int32(i), 1
	}
	// parity[v] is the weight parity of the path from v to its parent.
	find := func(v int32) (int32, int8) {
		var odd int8
		for parent[v] != v {
			up := parent[v]
			parity[v] ^= parity[up]
			parent[v] = parent[up]
			odd ^= parity[v]
			v = parent[v]
		}
		return v, odd
	}
	added := 0
	for _, e := range edges {
		a, oddA := find(int32(e[0]))
		b, oddB := find(int32(e[1]))
		closing := oddA ^ oddB ^ int8(e[2])
		if a == b {
			if closing == 0 {
				added++
			}
			continue
		}
		if size[a] > size[b] {
			a, b = b, a
		}
		parent[a], parity[a] = b, closing
		size[b] += size[a]
		added++
	}
	return added
}
