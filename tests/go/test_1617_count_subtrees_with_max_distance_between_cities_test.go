package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countSubgraphsForEachDiameter(4, [][]int{{1, 2}, {2, 3}, {2, 4}}), []int{3, 4, 0})
	equal(t, countSubgraphsForEachDiameter(2, [][]int{{1, 2}}), []int{1})
	equal(t, countSubgraphsForEachDiameter(3, [][]int{{1, 2}, {2, 3}}), []int{2, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		n := r.between(2, 9)
		tree := r.tree(n)
		distance, want := distances(n, tree), make([]int, n-1)
		for mask := 1; mask < 1<<n; mask++ {
			links, widest := 0, 0
			for _, e := range tree {
				links += mask >> e[0] & 1 * (mask >> e[1] & 1)
			}
			for a := range n {
				for b := range n {
					widest = max(widest, distance[a][b]*(mask>>a&1)*(mask>>b&1))
				}
			}
			if links == bits.OnesCount(uint(mask))-1 && widest > 0 {
				want[widest-1]++
			}
		}
		equal(t, countSubgraphsForEachDiameter(n, shift(tree, 1)), want, tree)
	}
}

func TestLarge(t *testing.T) {
	got := within(t, 50, func() []int { return countSubgraphsForEachDiameter(15, shift(star(15), 1)) })
	equal(t, got[:3], []int{14, 1<<14 - 15, 0})
	got = countSubgraphsForEachDiameter(15, shift(line(15), 1))
	for i, ways := range got {
		equal(t, ways, 14-i)
	}
}
