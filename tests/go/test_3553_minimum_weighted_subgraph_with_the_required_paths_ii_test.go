package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumWeight([][]int{{0, 1, 2}, {1, 2, 3}, {1, 3, 5}, {1, 4, 4}, {2, 5, 6}}, [][]int{{2, 3, 4}, {0, 2, 5}}), []int{12, 11})
	equal(t, minimumWeight([][]int{{1, 0, 8}, {0, 2, 7}}, [][]int{{0, 1, 2}}), []int{15})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 800 {
		n := r.between(3, 9)
		edges := r.tree(n)
		for i := range edges {
			edges[i] = append(edges[i], r.between(1, 9))
		}
		var queries [][]int
		for range 6 {
			queries = append(queries, r.Perm(n)[:3])
		}
		want := make([]int, len(queries))
		for i, q := range queries {
			want[i] = 1 << 30
			// Try every connected edge subset.
			for mask := range 1 << len(edges) {
				group := make([]int, n)
				for v := range group {
					group[v] = v
				}
				weight := 0
				for j, e := range edges {
					if mask>>j&1 == 1 {
						weight += e[2]
						from, to := group[e[0]], group[e[1]]
						for v := range group {
							if group[v] == from {
								group[v] = to
							}
						}
					}
				}
				if group[q[0]] == group[q[2]] && group[q[1]] == group[q[2]] {
					want[i] = min(want[i], weight)
				}
			}
		}
		equal(t, minimumWeight(edges, queries), want, edges, queries)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	for _, edges := range [][][]int{line(n), star(n)} {
		queries := make([][]int, n)
		for i := range edges {
			edges[i] = append(edges[i], 10000)
		}
		for i := range queries {
			queries[i] = []int{1, 2 + i%(n-3), n - 1}
		}
		got := within(t, 500, func() []int { return minimumWeight(edges, queries) })
		if edges[1][0] == 1 {
			equal(t, got[7], 10000*(n-2))
		} else {
			equal(t, got[7], 30000)
		}
	}
}
