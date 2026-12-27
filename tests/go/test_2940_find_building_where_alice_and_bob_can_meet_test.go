package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, leftmostBuildingQueries([]int{6, 4, 8, 5, 2, 7}, [][]int{{0, 1}, {0, 3}, {2, 4}, {3, 4}, {2, 2}}), []int{2, 5, -1, 5, 2})
	equal(t, leftmostBuildingQueries([]int{5, 3, 8, 2, 6, 1, 4, 6}, [][]int{{0, 7}, {3, 5}, {5, 2}, {3, 0}, {1, 6}}), []int{7, 6, -1, 4, 6})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(1, 12)
		heights, queries := r.ints(n, 1, r.pick(4, 1000000000)), r.grid(15, 2, 0, n-1)
		want := make([]int, len(queries))
		for i, q := range queries {
			want[i] = -1
			for j := n - 1; j >= 0; j-- {
				reach := func(from int) bool { return from == j || from < j && heights[from] < heights[j] }
				if reach(q[0]) && reach(q[1]) {
					want[i] = j
				}
			}
		}
		equal(t, leftmostBuildingQueries(heights, queries), want, heights, queries)
	}
}

func TestLarge(t *testing.T) {
	const n = 50000
	r := newRandom()
	heights := make([]int, n)
	for i := range heights {
		heights[i] = n - i
	}
	heights[n-1] = 1000000000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{0, i%(n-2) + 1}
	}
	got := within(t, 200, func() []int { return leftmostBuildingQueries(heights, queries) })
	equal(t, slices.Min(got), n-1)
	within(t, 200, func() []int { return leftmostBuildingQueries(r.ints(n, 1, 1000000000), r.grid(n, 2, 0, n-1)) })
}
