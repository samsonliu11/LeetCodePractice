// Time: O(n^2 + n * p / w)
// Space: O(n^2 / w), where w = 64 is the word size
// Topic: Tree, Graph, Bit Manipulation

func checkWays(pairs [][]int) int {
	const limit = 501
	type set [limit/64 + 1]uint64
	related, degree := make([]set, limit), make([]int, limit)
	for _, p := range pairs {
		for side := range 2 {
			v, u := p[side], p[1-side]
			related[v][u/64] |= 1 << (u % 64)
			degree[v]++
		}
	}
	nodes, widest := 0, 0
	for v := range related {
		if degree[v] > 0 {
			related[v][v/64] |= 1 << (v % 64)
			nodes++
			widest = max(widest, degree[v])
		}
	}
	if widest != nodes-1 {
		return 0
	}

	// The parent of v has the smallest degree among related nodes of degree at least degree[v],
	// and must be related to everything v is related to.
	ways, roots := 1, 0
	for v, own := range degree {
		if own == 0 {
			continue
		}
		parent := -1
		for u, d := range degree {
			if u != v && d >= own && related[v][u/64]>>(u%64)&1 == 1 && (parent < 0 || d < degree[parent]) {
				parent = u
			}
		}
		if parent < 0 {
			roots++
			continue
		}
		for i, word := range related[v] {
			if word&^related[parent][i] != 0 {
				return 0
			}
		}
		if degree[parent] == own {
			ways = 2
		}
	}
	if roots > 1 {
		return 0
	}
	return ways
}
