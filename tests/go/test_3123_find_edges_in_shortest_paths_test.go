package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findAnswer(6, [][]int{{0, 1, 4}, {0, 2, 1}, {1, 3, 2}, {1, 4, 3}, {1, 5, 1}, {2, 3, 1}, {3, 5, 3}, {4, 5, 2}}), []bool{true, true, true, false, true, true, true, false})
	equal(t, findAnswer(4, [][]int{{2, 0, 1}, {0, 1, 1}, {0, 3, 4}, {3, 2, 2}}), []bool{true, false, false, true})
}

func randomWeighted(r random, n, count, top int) [][]int {
	used := map[[2]int]bool{}
	var edges [][]int
	for range count {
		a, b := r.Intn(n), r.Intn(n)
		if a != b && !used[[2]int{a, b}] {
			used[[2]int{a, b}], used[[2]int{b, a}] = true, true
			edges = append(edges, []int{a, b, r.between(1, top)})
		}
	}
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 7)
		edges := randomWeighted(r, n, r.between(1, 14), r.pick(1, 3, 6))
		if len(edges) == 0 {
			continue
		}
		best, want := 1<<30, make([]bool, len(edges))
		seen, path := make([]bool, n), []int{}
		var walk func(v, length int)
		walk = func(v, length int) {
			if v == n-1 {
				if length < best {
					best = length
					clear(want)
				}
				for _, id := range path {
					want[id] = want[id] || length == best
				}
				return
			}
			seen[v] = true
			for i, e := range edges {
				for side := range 2 {
					if e[side] == v && !seen[e[1-side]] {
						path = append(path, i)
						walk(e[1-side], length+e[2])
						path = path[:len(path)-1]
					}
				}
			}
			seen[v] = false
		}
		walk(0, 0)
		equal(t, findAnswer(n, edges), want, n, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, n := range []int{400, 20000, 50000} {
		edges := randomWeighted(r, n, 50000, 100000)
		within(t, 1000, func() []bool { return findAnswer(n, edges) })
	}
	path := make([][]int, 49999)
	for i := range path {
		path[i] = []int{i, i + 1, 100000}
	}
	ok(t, !slices.Contains(within(t, 1000, func() []bool { return findAnswer(50000, path) }), false))
}
