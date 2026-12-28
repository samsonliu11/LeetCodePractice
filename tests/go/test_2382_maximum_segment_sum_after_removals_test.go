package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumSegmentSum([]int{1, 2, 5, 6, 1}, []int{0, 3, 2, 4, 1}), []int64{14, 7, 2, 2, 0})
	equal(t, maximumSegmentSum([]int{3, 2, 11, 1}, []int{3, 2, 1, 0}), []int64{16, 5, 3, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 12)
		nums, order := r.ints(n, 1, r.pick(3, 1000000000)), r.Perm(n)
		left, want := slices.Clone(nums), make([]int64, n)
		for i, q := range order {
			left[q] = 0
			run := 0
			for _, x := range left {
				if run += x; x == 0 {
					run = 0
				}
				want[i] = max(want[i], int64(run))
			}
		}
		equal(t, maximumSegmentSum(nums, order), want, nums, order)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, order := make([]int, n), make([]int, n)
	for i := range n {
		nums[i], order[i] = 1000000000, i
	}
	got := within(t, 50, func() []int64 { return maximumSegmentSum(nums, order) })
	for i, x := range got {
		equal(t, x, int64(n-1-i)*1000000000)
	}
}
