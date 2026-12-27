// Time: O((n + q) * log V), where V bounds the XOR sums
// Space: O(n log V + q)
// Topic: Tree, Trie, Bit Manipulation, Offline Queries

func kthSmallest(par []int, vals []int, queries [][]int) []int {
	const bits = 17
	type node struct {
		child [2]int32
		count int32
	}
	n := len(par)
	children, asked := make([][]int, n), make([][]int, n)
	for v := 1; v < n; v++ {
		children[par[v]] = append(children[par[v]], v)
	}
	for i, q := range queries {
		asked[q[0]] = append(asked[q[0]], i)
	}
	trie := make([]node, 1, n*(bits+1)+1)
	insert := func(x int) int32 {
		root := int32(len(trie))
		for b := bits - 1; b >= 0; b-- {
			created := node{count: 1}
			created.child[x>>b&1] = int32(len(trie) + 1)
			trie = append(trie, created)
		}
		trie = append(trie, node{count: 1})
		return root
	}
	// merge consumes both tries; count is the number of distinct leaves below a node.
	var merge func(a, b int32, level int) int32
	merge = func(a, b int32, level int) int32 {
		if a == 0 || b == 0 {
			return a + b
		}
		if level > 0 {
			x, y := &trie[a], &trie[b]
			x.child[0] = merge(x.child[0], y.child[0], level-1)
			x.child[1] = merge(x.child[1], y.child[1], level-1)
			x.count = trie[x.child[0]].count + trie[x.child[1]].count
		}
		return a
	}

	answer := make([]int, len(queries))
	var visit func(v, above int) int32
	visit = func(v, above int) int32 {
		sum := above ^ vals[v]
		root := insert(sum)
		for _, u := range children[v] {
			root = merge(root, visit(u, sum), bits)
		}
		for _, i := range asked[v] {
			k := int32(queries[i][1])
			if k > trie[root].count {
				answer[i] = -1
				continue
			}
			at := root
			for b := bits - 1; b >= 0; b-- {
				side := 0
				if zeros := trie[trie[at].child[0]].count; k > zeros {
					k -= zeros
					side = 1
				}
				answer[i] |= side << b
				at = trie[at].child[side]
			}
		}
		return root
	}
	visit(0, 0)
	return answer
}
