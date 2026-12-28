package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, kthSmallestProduct([]int{2, 5}, []int{3, 4}, int64(2)), int64(8))
	equal(t, kthSmallestProduct([]int{-4, -2, 0, 3}, []int{2, 4}, int64(6)), int64(0))
	equal(t, kthSmallestProduct([]int{-2, -1, 0, 1, 2}, []int{-3, -1, 2, 4, 5}, int64(3)), int64(-6))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		low := r.pick(-9, -3, 0, 1)
		high := r.between(low, 9)
		if r.Intn(4) == 0 {
			low, high = -9, r.pick(-1, 0)
		}
		a, b := sorted(r.ints(r.between(1, 6), low, high)), sorted(r.ints(r.between(1, 6), r.pick(-9, 0, 2), 9))
		var all []int
		for _, x := range a {
			for _, y := range b {
				all = append(all, x*y)
			}
		}
		slices.Sort(all)
		for i, want := range all {
			equal(t, kthSmallestProduct(a, b, int64(i+1)), int64(want), a, b, i+1)
			equal(t, kthSmallestProduct(b, a, int64(i+1)), int64(want), b, a, i+1)
		}
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 4*i - 100000
	}
	all := int64(n) * int64(n)
	equal(t, within(t, 100, func() int64 { return kthSmallestProduct(nums, nums, all) }), int64(10000000000))
	equal(t, within(t, 100, func() int64 { return kthSmallestProduct(nums, nums, 1) }), int64(-100000*99996))
	within(t, 100, func() int64 { return kthSmallestProduct(nums, nums, all/2) })
	equal(t, kthSmallestProduct([]int{0}, nums, all/int64(n)), int64(0))
}
