package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, findMedian(2, [][]int{{0, 1, 7}}, [][]int{{1, 0}, {0, 1}}), []int{0, 1})
	equal(t, findMedian(3, [][]int{{0, 1, 2}, {2, 0, 4}}, [][]int{{0, 1}, {2, 0}, {1, 2}}), []int{1, 0, 2})
	equal(t, findMedian(5, [][]int{{0, 1, 2}, {0, 2, 5}, {1, 3, 1}, {2, 4, 3}}, [][]int{{3, 4}, {1, 2}}), []int{2, 2})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(2, 12)
		edges, limit := r.tree(n), r.pick(1, 5, 1000000000)
		for i := range edges {
			edges[i] = append(edges[i], r.between(1, limit))
		}
		var queries [][]int
		var want []int
		for u := range n {
			for v := range n {
				queries = append(queries, []int{u, v})
				// Trace the path, then walk it.
				var path [][2]int
				var trace func(at, from, walked int) bool
				trace = func(at, from, walked int) bool {
					path = append(path, [2]int{at, walked})
					if at == v {
						return true
					}
					for _, e := range edges {
						for side := range 2 {
							if e[side] == at && e[1-side] != from && trace(e[1-side], at, walked+e[2]) {
								return true
							}
						}
					}
					path = path[:len(path)-1]
					return false
				}
				trace(u, -1, 0)
				for _, p := range path {
					if 2*p[1] >= path[len(path)-1][1] {
						want = append(want, p[0])
						break
					}
				}
			}
		}
		equal(t, findMedian(n, edges, queries), want, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n := 100000
	path := line(n)
	for i := range path {
		path[i] = append(path[i], 1000000000)
	}
	queries, want := make([][]int, n), make([]int, n)
	for i := range queries {
		queries[i] = []int{i, n - 1}
		want[i] = i + (n-i)/2
	}
	equal(t, within(t, 300, func() []int { return findMedian(n, path, queries) }), want)
	// A complete binary tree maximizes the number of light edges per path.
	for v := 1; v < n; v++ {
		path[v-1] = []int{(v - 1) / 2, v, 1}
	}
	for i := range queries {
		queries[i] = []int{r.Intn(n), r.Intn(n)}
	}
	within(t, 300, func() []int { return findMedian(n, path, queries) })
}
