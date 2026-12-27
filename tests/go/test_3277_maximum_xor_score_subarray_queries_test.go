package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumSubarrayXor([]int{2, 8, 4, 32, 16, 1}, [][]int{{0, 2}, {1, 4}, {0, 5}}), []int{12, 60, 60})
	equal(t, maximumSubarrayXor([]int{0, 7, 3, 2, 8, 5, 1}, [][]int{{0, 3}, {1, 5}, {2, 4}, {2, 6}, {5, 6}}), []int{7, 14, 11, 14, 5})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 800; round++ {
		n := r.between(1, 9)
		nums := r.ints(n, 0, r.pick(7, 1<<31-1))
		var queries [][]int
		var want []int
		for left := range n {
			for right := left; right < n; right++ {
				best := 0
				for i := left; i <= right; i++ {
					for j := i; j <= right; j++ {
						a := slices.Clone(nums[i : j+1])
						for len(a) > 1 {
							for x := range len(a) - 1 {
								a[x] ^= a[x+1]
							}
							a = a[:len(a)-1]
						}
						best = max(best, a[0])
					}
				}
				queries, want = append(queries, []int{left, right}), append(want, best)
			}
		}
		equal(t, maximumSubarrayXor(nums, queries), want, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums, queries := r.ints(2000, 0, 1<<31-1), make([][]int, 100000)
	for i := range queries {
		left := r.Intn(2000)
		queries[i] = []int{left, r.between(left, 1999)}
	}
	within(t, 200, func() []int { return maximumSubarrayXor(nums, queries) })
}
