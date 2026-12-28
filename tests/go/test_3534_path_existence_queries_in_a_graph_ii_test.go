package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, pathExistenceQueries(5, []int{1, 8, 3, 4, 2}, 3, [][]int{{0, 3}, {2, 4}}), []int{1, 1})
	equal(t, pathExistenceQueries(5, []int{5, 3, 1, 9, 10}, 2, [][]int{{0, 1}, {0, 2}, {2, 3}, {4, 3}}), []int{1, 2, -1, 1})
	equal(t, pathExistenceQueries(3, []int{3, 6, 1}, 1, [][]int{{0, 0}, {0, 1}, {1, 2}}), []int{0, -1, -1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 10)
		nums, limit := r.ints(n, 0, r.pick(3, 15, 40)), r.between(0, 8)
		var edges, queries [][]int
		for a := range n {
			for b := range n {
				queries = append(queries, []int{a, b})
				if a != b && max(nums[a]-nums[b], nums[b]-nums[a]) <= limit {
					edges = append(edges, []int{a, b})
				}
			}
		}
		apart := distances(n, edges)
		want := make([]int, len(queries))
		for i, q := range queries {
			if want[i] = apart[q[0]][q[1]]; want[i] >= n {
				want[i] = -1
			}
		}
		equal(t, pathExistenceQueries(n, nums, limit, queries), want, nums, limit)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, queries, want := make([]int, n), make([][]int, n), make([]int, n)
	for i := range n {
		nums[i], queries[i], want[i] = i, []int{n - 1, i}, n-1-i
	}
	equal(t, within(t, 300, func() []int { return pathExistenceQueries(n, nums, 1, queries) }), want)
	equal(t, pathExistenceQueries(n, nums, 0, queries[:1]), []int{-1})
	equal(t, pathExistenceQueries(1, []int{5}, 0, [][]int{{0, 0}}), []int{0})
}
