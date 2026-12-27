package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, subarrayMajority([]int{1, 1, 2, 2, 1, 1}, [][]int{{0, 5, 4}, {0, 3, 3}, {2, 3, 2}}), []int{1, -1, 2})
	equal(t, subarrayMajority([]int{3, 2, 3, 2, 3, 2, 3}, [][]int{{0, 6, 4}, {1, 5, 2}, {2, 4, 1}, {3, 3, 1}}), []int{3, 2, 3, 2})
}

func rangeQueries(r random, n, count int) [][]int {
	queries := make([][]int, count)
	for i := range queries {
		low := r.Intn(n)
		high := r.between(low, n-1)
		queries[i] = []int{low, high, r.between(1, 1+(high-low)/r.pick(1, 2, 4))}
	}
	return queries
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 30)
		nums, queries := r.ints(n, 1, r.pick(2, 5, 1000000000)), rangeQueries(r, n, 20)
		want := make([]int, len(queries))
		for i, q := range queries {
			want[i] = -1
			best := q[2]
			for _, x := range sorted(nums[q[0] : q[1]+1]) {
				frequency := 0
				for _, y := range nums[q[0] : q[1]+1] {
					if x == y {
						frequency++
					}
				}
				if frequency > best || frequency == best && want[i] < 0 {
					want[i], best = x, frequency
				}
			}
		}
		equal(t, subarrayMajority(nums, queries), want, nums, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 10000
	for _, top := range []int{1, 100, 1000000000} {
		nums, queries := r.ints(n, 1, top), rangeQueries(r, n, 50000)
		within(t, 1000, func() []int { return subarrayMajority(nums, queries) })
	}
}
