package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, interactionCosts(3, [][]int{{0, 1}, {1, 2}}, []int{1, 1, 1}), int64(4))
	equal(t, interactionCosts(3, [][]int{{0, 1}, {1, 2}}, []int{3, 2, 3}), int64(2))
	equal(t, interactionCosts(4, [][]int{{0, 1}, {0, 2}, {0, 3}}, []int{1, 1, 4, 4}), int64(3))
	equal(t, interactionCosts(2, [][]int{{0, 1}}, []int{9, 8}), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 14)
		edges, group := r.tree(n), r.ints(n, 1, r.pick(1, 3, 20))
		between, want := distances(n, edges), 0
		for a := range n {
			for b := range a {
				if group[a] == group[b] {
					want += between[a][b]
				}
			}
		}
		equal(t, interactionCosts(n, edges, group), int64(want), edges, group)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	group := make([]int, n)
	for i := range group {
		group[i] = 20
	}
	equal(t, within(t, 60, func() int64 { return interactionCosts(n, line(n), group) }), int64(n*(n*n-1)/6))
	equal(t, within(t, 60, func() int64 { return interactionCosts(n, star(n), group) }), int64((n-1)*(n-1)))
	for i := range group {
		group[i] = i%20 + 1
	}
	// Twenty interleaved groups with distances that are multiples of 20.
	m := n / 20
	equal(t, within(t, 60, func() int64 { return interactionCosts(n, line(n), group) }), int64(400*(m*(m*m-1)/6)))
}
