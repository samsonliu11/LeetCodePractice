package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximizeSumOfWeights([][]int{{0, 1, 4}, {0, 2, 2}, {2, 3, 12}, {2, 4, 6}}, 2), int64(22))
	equal(t, maximizeSumOfWeights([][]int{{0, 1, 5}, {1, 2, 10}, {0, 3, 15}, {3, 4, 20}, {3, 5, 5}, {0, 6, 10}}, 3), int64(65))
}

func weighted(r random, edges [][]int, low, high int) [][]int {
	result := make([][]int, len(edges))
	for i, e := range edges {
		result[i] = []int{e[0], e[1], r.between(low, high)}
	}
	return result
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(2, 10)
		edges, k := weighted(r, r.tree(n), 1, r.pick(2, 9, 1000000)), r.between(1, min(4, n-1))
		want := 0
		for mask := range 1 << len(edges) {
			degree, sum := make([]int, n), 0
			for i, e := range edges {
				if mask>>i&1 == 1 {
					degree[e[0]]++
					degree[e[1]]++
					sum += e[2]
				}
			}
			if slices.Max(degree) <= k {
				want = max(want, sum)
			}
		}
		equal(t, maximizeSumOfWeights(edges, k), int64(want), edges, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	path, hub, bush := weighted(r, line(n), 1000000, 1000000), weighted(r, star(n), 1000000, 1000000), weighted(r, r.tree(n), 1, 1000000)
	equal(t, within(t, 500, func() int64 { return maximizeSumOfWeights(path, 1) }), int64(n/2*1000000))
	equal(t, within(t, 500, func() int64 { return maximizeSumOfWeights(hub, 50000) }), int64(50000*1000000))
	within(t, 500, func() int64 { return maximizeSumOfWeights(bush, 2) })
}
