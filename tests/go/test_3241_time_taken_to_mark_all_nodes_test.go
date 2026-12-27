package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, timeTaken([][]int{{0, 1}, {0, 2}}), []int{2, 4, 3})
	equal(t, timeTaken([][]int{{0, 1}}), []int{1, 2})
	equal(t, timeTaken([][]int{{2, 4}, {0, 1}, {2, 3}, {0, 2}}), []int{4, 6, 3, 5, 5})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(2, 10)
		edges := r.tree(n)
		want := make([]int, n)
		for source := range want {
			marked := make([]int, n)
			for v := range marked {
				marked[v] = -1
			}
			marked[source] = 0
			for now := 1; slices.Contains(marked, -1); now++ {
				for _, e := range edges {
					for side := range 2 {
						v, u := e[side], e[1-side]
						if marked[v] < 0 && marked[u] >= 0 && marked[u] <= now-2+v%2 {
							marked[v] = now
						}
					}
				}
			}
			want[source] = slices.Max(marked)
		}
		equal(t, timeTaken(edges), want, edges)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	got := within(t, 300, func() []int { return timeTaken(line(n)) })
	equal(t, []int{got[0], got[n-1]}, []int{50000 + 2*49999, 2*50000 + 49999})
	equal(t, within(t, 300, func() []int { return timeTaken(star(n)) })[0], 2)
}
