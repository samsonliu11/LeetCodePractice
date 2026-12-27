package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, rangeWeightedSum([]int{1, 2, 3, 4, 5}, [][]int{{2, 0, 2}, {1, 2, 6}, {2, 1, 3}, {2, 3, 4}}), []int64{14, 26, 14})
	equal(t, rangeWeightedSum([]int{10, 20}, [][]int{{1, 0, 5}, {1, 1, 15}}), []int64{})
	equal(t, rangeWeightedSum([]int{2, 3, 3, 6}, [][]int{{2, 0, 3}, {2, 3, 3}, {1, 3, 4}, {2, 0, 3}, {2, 1, 3}}), []int64{41, 6, 33, 21})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n, top := r.between(1, 10), r.pick(5, 100000)
		nums := r.ints(n, 1, top)
		original, current, want := slices.Clone(nums), slices.Clone(nums), []int64{}
		var queries [][]int
		for range 12 {
			if r.Intn(2) == 0 {
				i, x := r.Intn(n), r.between(1, top)
				current[i] = x
				queries = append(queries, []int{1, i, x})
				continue
			}
			low := r.Intn(n)
			high := r.between(low, n-1)
			sum := 0
			for i := low; i <= high; i++ {
				sum += (i - low + 1) * current[i]
			}
			queries, want = append(queries, []int{2, low, high}), append(want, int64(sum))
		}
		equal(t, rangeWeightedSum(nums, queries), want, nums, queries)
		equal(t, nums, original)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	queries := make([][]int, n)
	for i := range queries {
		queries[i] = []int{2, 0, n - 1}
		if i%2 == 1 {
			queries[i] = []int{1, r.Intn(n), 100000}
		}
	}
	got := within(t, 300, func() []int64 { return rangeWeightedSum(r.ints(n, 100000, 100000), queries) })
	equal(t, []int64{got[0], got[n/2-1]}, []int64{500005000000000, 500005000000000})
}
