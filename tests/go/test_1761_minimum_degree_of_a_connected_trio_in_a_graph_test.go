package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minTrioDegree(6, [][]int{{1, 2}, {1, 3}, {3, 2}, {4, 1}, {5, 2}, {3, 6}}), 3)
	equal(t, minTrioDegree(7, [][]int{{1, 3}, {4, 1}, {4, 3}, {2, 5}, {5, 6}, {6, 7}, {7, 5}, {2, 6}}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n, density := r.between(2, 8), r.between(1, 4)
		var edges [][]int
		linked := map[[2]int]bool{}
		for a := 1; a <= n; a++ {
			for b := 1; b < a; b++ {
				if r.Intn(5) <= density {
					edges = append(edges, []int{a, b})
					linked[[2]int{a, b}], linked[[2]int{b, a}] = true, true
				}
			}
		}
		if len(edges) == 0 {
			continue
		}
		want := -1
		for mask := range 1 << n {
			var trio []int
			for v := range n {
				if mask>>v&1 == 1 {
					trio = append(trio, v+1)
				}
			}
			if len(trio) != 3 || !linked[[2]int{trio[0], trio[1]}] || !linked[[2]int{trio[0], trio[2]}] || !linked[[2]int{trio[1], trio[2]}] {
				continue
			}
			degree := 0
			for _, e := range edges {
				if slices.Contains(trio, e[0]) != slices.Contains(trio, e[1]) {
					degree++
				}
			}
			if want < 0 || degree < want {
				want = degree
			}
		}
		equal(t, minTrioDegree(n, edges), want, n, edges)
	}
}

func TestLarge(t *testing.T) {
	n := 400
	var full, bipartite [][]int
	for a := 1; a <= n; a++ {
		for b := 1; b < a; b++ {
			full = append(full, []int{a, b})
			if (a+b)%2 == 1 {
				bipartite = append(bipartite, []int{a, b})
			}
		}
	}
	equal(t, within(t, 200, func() int { return minTrioDegree(n, full) }), 3*397)
	equal(t, within(t, 200, func() int { return minTrioDegree(n, bipartite) }), -1)
}
