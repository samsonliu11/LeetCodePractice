package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, resultArray([]int{1, 2, 3, 4, 5}, 3, [][]int{{2, 2, 0, 2}, {3, 3, 3, 0}, {0, 1, 0, 1}}), []int{2, 2, 2})
	equal(t, resultArray([]int{1, 2, 4, 8, 16, 32}, 4, [][]int{{0, 2, 0, 2}, {0, 2, 0, 1}}), []int{1, 0})
	equal(t, resultArray([]int{1, 1, 2, 1, 1}, 2, [][]int{{2, 1, 0, 1}}), []int{5})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n, k, top := r.between(1, 10), r.between(1, 5), r.pick(5, 1000000000)
		nums := r.ints(n, 1, top)
		current := slices.Clone(nums)
		queries, want := make([][]int, 8), make([]int, 8)
		for i := range queries {
			q := []int{r.Intn(n), r.between(1, top), r.Intn(n), r.Intn(k)}
			queries[i] = q
			current[q[0]] = q[1]
			product := 1
			for _, x := range current[q[2]:] {
				product = product * (x % k) % k
				if product == q[3] {
					want[i]++
				}
			}
		}
		equal(t, resultArray(nums, k, queries), want, nums, k, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	queries := make([][]int, 20000)
	for i := range queries {
		queries[i] = []int{r.Intn(n), 1000000000, 0, 1}
	}
	equal(t, within(t, 500, func() []int { return resultArray(r.ints(n, 1, 1), 3, queries) })[19999], n)
	within(t, 500, func() []int { return resultArray(r.ints(n, 1, 1000000000), 5, queries) })
}
