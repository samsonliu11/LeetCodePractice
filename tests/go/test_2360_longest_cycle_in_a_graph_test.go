package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, longestCycle([]int{3, 3, 4, 2, 3}), 3)
	equal(t, longestCycle([]int{2, -1, 3, 1}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		n := r.between(2, 9)
		edges := make([]int, n)
		for i := range edges {
			edges[i] = r.between(-1, n-1)
			if edges[i] == i {
				edges[i] = -1
			}
		}
		want := -1
		for v := range n {
			at := v
			for steps := 1; steps <= n && at >= 0; steps++ {
				if at = edges[at]; at == v {
					want = max(want, steps)
					break
				}
			}
		}
		equal(t, longestCycle(edges), want, edges)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	ring, path := make([]int, n), make([]int, n)
	for i := range n {
		ring[i], path[i] = (i+1)%n, i-1
	}
	equal(t, within(t, 50, func() int { return longestCycle(ring) }), n)
	equal(t, within(t, 50, func() int { return longestCycle(path) }), -1)
}
