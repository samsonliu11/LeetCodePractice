package solution

import (
	"math/big"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, assignEdgeWeights([][]int{{1, 2}}, [][]int{{1, 1}, {1, 2}}), []int{0, 1})
	equal(t, assignEdgeWeights([][]int{{1, 2}, {1, 3}, {3, 4}, {3, 5}}, [][]int{{1, 4}, {3, 4}, {2, 5}}), []int{2, 1, 4})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		n := r.between(2, 12)
		edges := shift(r.tree(n), 1)
		between := distances(n+1, edges)
		var queries [][]int
		var want []int
		for u := 1; u <= n; u++ {
			for v := 1; v <= n; v++ {
				odd := 0
				for mask := range 1 << between[u][v] {
					odd += (between[u][v] + bits.OnesCount(uint(mask))) % 2
				}
				queries, want = append(queries, []int{u, v}), append(want, odd)
			}
		}
		equal(t, assignEdgeWeights(edges, queries), want, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n := 100000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{r.between(1, n), r.between(1, n)}
	}
	queries[0] = []int{1, n}
	path := shift(line(n), 1)
	power := new(big.Int).Exp(big.NewInt(2), big.NewInt(int64(n-2)), big.NewInt(1000000007))
	equal(t, within(t, 150, func() []int { return assignEdgeWeights(path, queries) })[0], int(power.Int64()))
	random := shift(r.tree(n), 1)
	within(t, 250, func() []int { return assignEdgeWeights(random, queries) })
	equal(t, assignEdgeWeights(shift(star(n), 1), [][]int{{2, n}, {1, n}}), []int{2, 1})
}
