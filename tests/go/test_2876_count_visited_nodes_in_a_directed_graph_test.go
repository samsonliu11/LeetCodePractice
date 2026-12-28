package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countVisitedNodes([]int{1, 2, 0, 0}), []int{3, 3, 3, 4})
	equal(t, countVisitedNodes([]int{1, 2, 3, 4, 0}), []int{5, 5, 5, 5, 5})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		n := r.between(2, 10)
		edges, want := make([]int, n), make([]int, n)
		for i := range edges {
			edges[i] = (i + r.between(1, n-1)) % n
		}
		for i := range want {
			seen := map[int]bool{}
			for v := i; !seen[v]; v = edges[v] {
				seen[v] = true
			}
			want[i] = len(seen)
		}
		equal(t, countVisitedNodes(edges), want, edges)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	ring, path := make([]int, n), make([]int, n)
	for i := range n {
		ring[i], path[i] = (i+1)%n, max(i-1, 0)
	}
	path[0] = 1
	equal(t, within(t, 50, func() []int { return countVisitedNodes(ring) })[n/2], n)
	equal(t, within(t, 50, func() []int { return countVisitedNodes(path) })[n-1], n)
}
