package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, findShortestCycle(7, [][]int{{0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 6}, {6, 3}}), 3)
	equal(t, findShortestCycle(4, [][]int{{0, 1}, {0, 2}}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 8)
		linked := r.grid(n, n, 0, 0)
		var edges [][]int
		percent := r.between(10, 60)
		for a := range n {
			for b := range a {
				if r.Intn(100) < percent {
					linked[a][b], linked[b][a] = 1, 1
					edges = append(edges, []int{a, b})
				}
			}
		}
		if len(edges) == 0 {
			continue
		}
		want := -1
		seen := make([]bool, n)
		var walk func(root, v, length int)
		walk = func(root, v, length int) {
			seen[v] = true
			for u := range n {
				if linked[v][u] == 1 && u == root && length > 2 && (want < 0 || length < want) {
					want = length
				}
				if linked[v][u] == 1 && !seen[u] {
					walk(root, u, length+1)
				}
			}
			seen[v] = false
		}
		for root := range n {
			walk(root, root, 1)
		}
		equal(t, findShortestCycle(n, edges), want, n, edges)
	}
}

func TestLarge(t *testing.T) {
	ring, path := make([][]int, 1000), make([][]int, 999)
	for i := range ring {
		ring[i] = []int{i, (i + 1) % 1000}
	}
	copy(path, ring)
	equal(t, within(t, 300, func() int { return findShortestCycle(1000, ring) }), 1000)
	equal(t, within(t, 300, func() int { return findShortestCycle(1000, path) }), -1)
}
