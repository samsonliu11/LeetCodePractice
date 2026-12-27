package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, secondMinimum(5, [][]int{{1, 2}, {1, 3}, {1, 4}, {3, 4}, {4, 5}}, 3, 5), 13)
	equal(t, secondMinimum(2, [][]int{{1, 2}}, 3, 2), 11)
}

func randomConnected(r random, n, extra int) [][]int {
	used := map[[2]int]bool{}
	var edges [][]int
	add := func(a, b int) {
		if a != b && !used[[2]int{a, b}] {
			used[[2]int{a, b}], used[[2]int{b, a}] = true, true
			edges = append(edges, []int{a + 1, b + 1})
		}
	}
	for _, e := range r.tree(n) {
		add(e[0], e[1])
	}
	for range extra {
		add(r.Intn(n), r.Intn(n))
	}
	return edges
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 8)
		edges := randomConnected(r, n, r.between(0, 6))
		time, change := r.between(1, 9), r.between(1, 9)
		// Every walk of the same length arrives at the same moment.
		at, now, arrivals := map[int]bool{1: true}, 0, []int{}
		for len(arrivals) < 2 {
			next := map[int]bool{}
			for _, e := range edges {
				next[e[0]] = next[e[0]] || at[e[1]]
				next[e[1]] = next[e[1]] || at[e[0]]
			}
			for now/change%2 == 1 {
				now++
			}
			now += time
			if at = next; at[n] {
				arrivals = append(arrivals, now)
			}
		}
		equal(t, secondMinimum(n, edges, time, change), arrivals[1], n, edges, time, change)
	}
}

func TestLarge(t *testing.T) {
	path := make([][]int, 9999)
	for i := range path {
		path[i] = []int{i + 1, i + 2}
	}
	equal(t, within(t, 200, func() int { return secondMinimum(10000, path, 1000, 1000) }), 10001*1000+10000*1000)
	edges := randomConnected(newRandom(), 10000, 10001)
	within(t, 200, func() int { return secondMinimum(10000, edges, 1, 1000) })
}
