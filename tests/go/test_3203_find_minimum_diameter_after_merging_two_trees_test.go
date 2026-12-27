package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumDiameterAfterMerge([][]int{{0, 1}, {0, 2}, {0, 3}}, [][]int{{0, 1}}), 3)
	equal(t, minimumDiameterAfterMerge([][]int{{0, 1}, {0, 2}, {0, 3}, {2, 4}, {2, 5}, {3, 6}, {2, 7}}, [][]int{{0, 1}, {0, 2}, {0, 3}, {2, 4}, {2, 5}, {3, 6}, {2, 7}}), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		n, m := r.between(1, 7), r.between(1, 7)
		first, second := r.tree(n), r.tree(m)
		want := n + m
		for a := range n {
			for b := range m {
				joined := append(append(clone2(first), shift(second, n)...), []int{a, n + b})
				widest := 0
				for _, row := range distances(n+m, joined) {
					widest = max(widest, slices.Max(row))
				}
				want = min(want, widest)
			}
		}
		equal(t, minimumDiameterAfterMerge(first, second), want, first, second)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	equal(t, within(t, 500, func() int { return minimumDiameterAfterMerge(line(n), line(n)) }), n+1)
	equal(t, within(t, 500, func() int { return minimumDiameterAfterMerge(star(n), nil) }), 2)
}
