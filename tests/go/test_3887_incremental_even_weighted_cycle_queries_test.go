package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfEdgesAdded(3, [][]int{{0, 1, 1}, {1, 2, 1}, {0, 2, 1}}), 2)
	equal(t, numberOfEdgesAdded(3, [][]int{{0, 1, 1}, {1, 2, 1}, {0, 2, 0}}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(3, 7)
		var edges [][]int
		for v := range n {
			for u := range v {
				if r.Intn(4) > 0 {
					edges = append(edges, []int{u, v, r.Intn(2)})
				}
			}
		}
		if len(edges) == 0 {
			continue
		}
		r.Shuffle(len(edges), func(i, j int) { edges[i], edges[j] = edges[j], edges[i] })
		// All cycles are even exactly when some vertex labelling explains every weight.
		labels, want := []int{}, 0
		for mask := range 1 << n {
			labels = append(labels, mask)
		}
		for _, e := range edges {
			var left []int
			for _, mask := range labels {
				if (mask>>e[0]^mask>>e[1])&1 == e[2] {
					left = append(left, mask)
				}
			}
			if len(left) > 0 {
				labels = left
				want++
			}
		}
		equal(t, numberOfEdgesAdded(n, edges), want, n, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n := 50000
	path := make([][]int, n-1)
	for i, v := range r.Perm(n - 1) {
		path[i] = []int{v, v + 1, 1}
	}
	path = append(path, []int{0, n - 1, 0})
	equal(t, within(t, 100, func() int { return numberOfEdgesAdded(n, path) }), n-1)
	path[n-1][2] = 1
	equal(t, within(t, 100, func() int { return numberOfEdgesAdded(n, path) }), n)
}
