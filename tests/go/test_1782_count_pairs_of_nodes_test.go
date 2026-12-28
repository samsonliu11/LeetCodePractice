package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countPairs(4, [][]int{{1, 2}, {2, 4}, {1, 3}, {2, 3}, {2, 1}}, []int{2, 3}), []int{6, 5})
	equal(t, countPairs(5, [][]int{{1, 5}, {1, 5}, {3, 4}, {2, 5}, {1, 3}, {5, 1}, {2, 3}, {2, 5}}, []int{1, 2, 3, 4, 5}), []int{10, 10, 9, 8, 6})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(2, 7)
		edges := make([][]int, r.between(1, 14))
		for i := range edges {
			pair := r.Perm(n)
			edges[i] = []int{pair[0] + 1, pair[1] + 1}
		}
		queries := r.ints(r.between(1, 5), 0, len(edges)-1)
		want := make([]int, len(queries))
		for i, q := range queries {
			for a := 1; a <= n; a++ {
				for b := a + 1; b <= n; b++ {
					incident := 0
					for _, e := range edges {
						if slices.Contains(e, a) || slices.Contains(e, b) {
							incident++
						}
					}
					if incident > q {
						want[i]++
					}
				}
			}
		}
		equal(t, countPairs(n, edges, queries), want, n, edges, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n, edges := 20000, make([][]int, 100000)
	for i := range edges {
		a := r.between(1, 20000)
		edges[i] = []int{a, a%20000 + 1}
	}
	queries := make([]int, 20)
	got := within(t, 400, func() []int { return countPairs(n, edges, queries) })
	ok(t, got[0] > n*(n-1)/2*98/100 && got[0] <= n*(n-1)/2, got[0])
	for i := range edges {
		edges[i] = []int{1, 2}
	}
	equal(t, countPairs(n, edges, []int{0, 99999}), []int{39997, 39997})
}
