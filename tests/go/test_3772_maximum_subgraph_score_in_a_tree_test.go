package solution

import (
	"math/bits"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxSubgraphScore(3, [][]int{{0, 1}, {1, 2}}, []int{1, 0, 1}), []int{1, 1, 1})
	equal(t, maxSubgraphScore(5, [][]int{{1, 0}, {1, 2}, {1, 3}, {3, 4}}, []int{0, 1, 0, 1, 1}), []int{2, 3, 2, 3, 3})
	equal(t, maxSubgraphScore(2, [][]int{{0, 1}}, []int{0, 0}), []int{-1, -1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 800 {
		n := r.between(2, 10)
		edges, good := r.tree(n), r.ints(n, 0, 1)
		want := make([]int, n)
		for v := range want {
			want[v] = -n
		}
		for mask := 1; mask < 1<<n; mask++ {
			// A forest is connected if it has one edge less than nodes.
			links, score := 0, 0
			for _, edge := range edges {
				if mask>>edge[0]&1 == 1 && mask>>edge[1]&1 == 1 {
					links++
				}
			}
			if links != bits.OnesCount(uint(mask))-1 {
				continue
			}
			for v := range n {
				if mask>>v&1 == 1 {
					score += 2*good[v] - 1
				}
			}
			for v := range n {
				if mask>>v&1 == 1 {
					want[v] = max(want[v], score)
				}
			}
		}
		equal(t, maxSubgraphScore(n, edges, good), want, edges, good)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	good := make([]int, n)
	for i := range good {
		good[i] = 1
	}
	got := within(t, 100, func() []int { return maxSubgraphScore(n, line(n), good) })
	equal(t, slices.Min(got), n)
	good[0] = 0
	got = within(t, 100, func() []int { return maxSubgraphScore(n, star(n), good) })
	equal(t, slices.Min(got), n-2)
	equal(t, maxSubgraphScore(n, star(n), make([]int, n))[7], -1)
}
