package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, kthSmallest([]int{-1, 0, 0}, []int{1, 1, 1}, [][]int{{0, 1}, {0, 2}, {0, 3}}), []int{0, 1, -1})
	equal(t, kthSmallest([]int{-1, 0, 1}, []int{5, 2, 7}, [][]int{{0, 1}, {1, 2}, {1, 3}, {2, 1}}), []int{0, 7, -1, 0})
}

func randomParents(r random, n int) []int {
	label := r.Perm(n)
	at := slices.Index(label, 0)
	label[0], label[at] = label[at], label[0]
	parent := make([]int, n)
	parent[0] = -1
	for i := 1; i < n; i++ {
		parent[label[i]] = label[r.Intn(i)]
	}
	return parent
}

func randomQueries(r random, n, count int) [][]int {
	queries := make([][]int, count)
	for i := range queries {
		queries[i] = []int{r.Intn(n), r.between(1, n)}
	}
	return queries
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 10)
		par, vals, queries := randomParents(r, n), r.ints(n, 0, r.pick(1, 7, 100000)), randomQueries(r, n, 8)
		want := make([]int, len(queries))
		for i, q := range queries {
			var sums []int
			for v := range n {
				sum, inside := 0, false
				for u := v; u >= 0; u = par[u] {
					sum ^= vals[u]
					inside = inside || u == q[0]
				}
				if inside && !slices.Contains(sums, sum) {
					sums = append(sums, sum)
				}
			}
			slices.Sort(sums)
			want[i] = -1
			if q[1] <= len(sums) {
				want[i] = sums[q[1]-1]
			}
		}
		equal(t, kthSmallest(par, vals, queries), want, par, vals, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	path := make([]int, n)
	for v := range path {
		path[v] = v - 1
	}
	vals, queries := r.ints(n, 0, 100000), randomQueries(r, n, n)
	for _, par := range [][]int{path, randomParents(r, n)} {
		within(t, 1000, func() []int { return kthSmallest(par, vals, queries) })
	}
}
