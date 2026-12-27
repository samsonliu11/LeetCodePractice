package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumCost(5, [][]int{{0, 1, 7}, {1, 3, 7}, {1, 2, 1}}, [][]int{{0, 3}, {3, 4}}), []int{1, -1})
	equal(t, minimumCost(3, [][]int{{0, 2, 7}, {0, 1, 15}, {1, 2, 6}, {1, 2, 1}}, [][]int{{1, 2}}), []int{0})
}

func randomInput(r random, n, edgeCount, queryCount, top int) ([][]int, [][]int) {
	edges, query := make([][]int, edgeCount), make([][]int, queryCount)
	for i := range edges {
		a := r.Intn(n)
		edges[i] = []int{a, (a + r.between(1, n-1)) % n, r.between(0, top)}
	}
	for i := range query {
		a := r.Intn(n)
		query[i] = []int{a, (a + r.between(1, n-1)) % n}
	}
	return edges, query
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(2, 6)
		edges, query := randomInput(r, n, r.between(0, 7), 4, 15)
		want := make([]int, len(query))
		for i, q := range query {
			want[i] = -1
			type state struct{ v, and int }
			seen := map[state]bool{{q[0], 15}: true}
			stack := []state{{q[0], 15}}
			for len(stack) > 0 {
				s := stack[len(stack)-1]
				stack = stack[:len(stack)-1]
				if s.v == q[1] && (want[i] < 0 || s.and < want[i]) {
					want[i] = s.and
				}
				for _, e := range edges {
					for side := range 2 {
						next := state{e[1-side], s.and & e[2]}
						if e[side] == s.v && !seen[next] {
							seen[next] = true
							stack = append(stack, next)
						}
					}
				}
			}
		}
		equal(t, minimumCost(n, edges, query), want, n, edges, query)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	edges, query := randomInput(r, 100000, 100000, 100000, 100000)
	within(t, 500, func() []int { return minimumCost(100000, edges, query) })
	for i := range edges {
		edges[i] = []int{i, (i + 1) % 100000, 98304 | i%2}
	}
	got := within(t, 500, func() []int { return minimumCost(100000, edges, query) })
	equal(t, []int{slices.Min(got), slices.Max(got)}, []int{98304, 98304})
}
