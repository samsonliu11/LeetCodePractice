package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumCount([]int{2, 1, 3, 1, 2}, [][]int{{1, 2}, {3, 3}}), []int{3, 4})
	equal(t, maximumCount([]int{2, 1, 4}, [][]int{{0, 1}}), []int{0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 500; round++ {
		n, top := r.between(2, 9), r.pick(4, 12)
		nums := r.ints(n, 1, top)
		current := slices.Clone(nums)
		queries, want := make([][]int, 12), make([]int, 12)
		count := func(part []int) int {
			seen := map[int]bool{}
			for _, x := range part {
				if slices.Contains([]int{2, 3, 5, 7, 11}, x) {
					seen[x] = true
				}
			}
			return len(seen)
		}
		for i := range queries {
			queries[i] = []int{r.Intn(n), r.between(1, top)}
			current[queries[i][0]] = queries[i][1]
			for k := 1; k < n; k++ {
				want[i] = max(want[i], count(current[:k])+count(current[k:]))
			}
		}
		equal(t, maximumCount(nums, queries), want, nums, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 50000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{r.Intn(n), r.pick(2, 3, 99991, 100000)}
	}
	within(t, 1000, func() []int { return maximumCount(r.ints(n, 2, 2), queries) })
	within(t, 1000, func() []int { return maximumCount(r.ints(n, 1, 100000), queries) })
}
