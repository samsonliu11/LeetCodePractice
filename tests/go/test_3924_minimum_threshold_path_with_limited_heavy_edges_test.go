package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumThreshold(6, [][]int{{0, 1, 5}, {1, 2, 3}, {3, 4, 4}, {4, 5, 1}, {1, 4, 2}}, 0, 3, 1), 4)
	equal(t, minimumThreshold(6, [][]int{{0, 1, 3}, {1, 2, 4}, {3, 4, 5}, {4, 5, 6}}, 0, 4, 1), -1)
	equal(t, minimumThreshold(4, [][]int{{0, 1, 2}, {1, 2, 2}, {2, 3, 2}, {3, 0, 2}}, 0, 0, 0), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 6)
		edges := make([][]int, r.between(0, 9))
		for i := range edges {
			edges[i] = []int{r.Intn(n), r.Intn(n), r.between(1, 9)}
		}
		source, target, k := r.Intn(n), r.Intn(n), r.between(0, len(edges))
		// The best threshold of a simple path is its (k+1)-th largest weight.
		want := -1
		var walk func(at, seen int, weights []int)
		walk = func(at, seen int, weights []int) {
			if at == target {
				needed := 0
				if len(weights) > k {
					needed = sorted(weights)[len(weights)-1-k]
				}
				if want < 0 || needed < want {
					want = needed
				}
				return
			}
			for _, edge := range edges {
				for side := range 2 {
					if to := edge[1-side]; edge[side] == at && seen>>to&1 == 0 {
						walk(to, seen|1<<to, append(slices.Clone(weights), edge[2]))
					}
				}
			}
		}
		walk(source, 1<<source, nil)
		equal(t, minimumThreshold(n, edges, source, target, k), want, n, edges, source, target, k)
	}
}

func TestLarge(t *testing.T) {
	n := 1000
	edges := line(n)
	for i := range edges {
		edges[i] = []int{edges[i][0], edges[i][1], 1000000000 - i}
	}
	// The k heaviest edges may stay heavy.
	equal(t, within(t, 10, func() int { return minimumThreshold(n, edges, 0, n-1, 500) }), 1000000000-500)
	equal(t, minimumThreshold(n, edges, 0, n-1, 999), 0)
	equal(t, minimumThreshold(n, edges, 0, n-1, 0), 1000000000)
	equal(t, minimumThreshold(2, nil, 0, 1, 0), -1)
}
