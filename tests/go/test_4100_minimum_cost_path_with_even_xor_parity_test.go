package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minActivationCost([][]int{{0, 1, 4}, {0, 2, 6}, {0, 3, 3}, {3, 4, 5}}, []int{3, 1, 7, 1, 3}), 7)
	equal(t, minActivationCost([][]int{{0, 1, 5}, {1, 2, 10}}, []int{1, 7, 3}), 5)
	equal(t, minActivationCost([][]int{{0, 1, 5}, {0, 2, 7}, {0, 3, 9}}, []int{1, 3, 5, 9}), -1)
	equal(t, minActivationCost([][]int{{1, 0, 8}}, []int{6, 9}), 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	none := 0
	for range 6000 {
		n := r.between(2, 12)
		edges := r.tree(n)
		for i := range edges {
			edges[i] = append(edges[i], r.between(1, r.pick(3, 1000000000)))
		}
		values := r.ints(n, 1, r.pick(2, 7, 1000000000))
		want := -1
		var walk func(v, from, cost, mixed int)
		walk = func(v, from, cost, mixed int) {
			mixed ^= values[v]
			if from >= 0 && bits.OnesCount(uint(mixed))%2 == 0 && (want < 0 || cost < want) {
				want = cost
			}
			for _, e := range edges {
				for side := range 2 {
					if e[side] == v && e[1-side] != from {
						walk(e[1-side], v, cost+e[2], mixed)
					}
				}
			}
		}
		for v := range n {
			walk(v, -1, 0, 0)
		}
		if want < 0 {
			none++
		}
		equal(t, minActivationCost(edges, values), want, edges, values)
	}
	ok(t, none > 50, none)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	weigh := func(edges [][]int) [][]int {
		for i := range edges {
			edges[i] = append(edges[i], 1000000000)
		}
		return edges
	}
	// With even values everywhere, any single edge is balanced.
	values := make([]int, n)
	for i := range values {
		values[i] = 3
	}
	deep := weigh(line(n))
	equal(t, within(t, 150, func() int { return minActivationCost(deep, values) }), 1000000000)
	// Two odd ends balance on a star too, but an even hub forces a path between two odd leaves.
	for i := range values {
		values[i] = 1
	}
	wide := weigh(star(n))
	equal(t, within(t, 150, func() int { return minActivationCost(wide, values) }), 1000000000)
	values[0] = 3
	equal(t, within(t, 150, func() int { return minActivationCost(wide, values) }), 2000000000)
	mixed := weigh(r.tree(n))
	within(t, 150, func() int { return minActivationCost(mixed, r.ints(n, 1, 1000000000)) })
}
