package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumSumQueries([]int{4, 3, 1, 2}, []int{2, 4, 9, 5}, [][]int{{4, 1}, {1, 3}, {2, 5}}), []int{6, 10, 7})
	equal(t, maximumSumQueries([]int{3, 2, 5}, []int{2, 3, 4}, [][]int{{4, 4}, {3, 2}, {1, 1}}), []int{9, 9, 9})
	equal(t, maximumSumQueries([]int{2, 1}, []int{2, 3}, [][]int{{3, 3}}), []int{-1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n, limit := r.between(1, 9), r.pick(4, 10, 1000000000)
		a, b, queries := r.ints(n, 1, limit), r.ints(n, 1, limit), r.grid(r.between(1, 9), 2, 1, limit)
		want := make([]int, len(queries))
		for i, q := range queries {
			want[i] = -1
			for j := range a {
				if a[j] >= q[0] && b[j] >= q[1] {
					want[i] = max(want[i], a[j]+b[j])
				}
			}
		}
		equal(t, maximumSumQueries(a, b, queries), want, a, b, queries)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	a, b, queries := make([]int, n), make([]int, n), make([][]int, n)
	for i := range n {
		// Nothing dominates anything, and smaller x comes with a smaller sum.
		a[i], b[i], queries[i] = 2*i+1, n-i, []int{1, i + 1}
	}
	got := within(t, 300, func() []int { return maximumSumQueries(a, b, queries) })
	equal(t, got[0], 2*n-1+1)
	equal(t, got[n-1], n+1)
	equal(t, maximumSumQueries(a, b, [][]int{{1000000000, 1000000000}}), []int{-1})
}
