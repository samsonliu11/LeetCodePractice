package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countRangeSum([]int{-2, 5, -1}, -2, 2), 3)
	equal(t, countRangeSum([]int{0}, 0, 0), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		nums := r.ints(r.between(1, 14), -r.pick(3, 50, 1<<31), r.pick(3, 50))
		lower := r.between(-60, 60)
		upper, want := r.between(lower, 60), 0
		for i := range nums {
			sum := 0
			for _, x := range nums[i:] {
				if sum += x; lower <= sum && sum <= upper {
					want++
				}
			}
		}
		kept := slices.Clone(nums)
		equal(t, countRangeSum(nums, lower, upper), want, nums, lower, upper)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	ones := r.ints(n, 1, 1)
	equal(t, within(t, 200, func() int { return countRangeSum(ones, 1, 100) }), 100*n-99*100/2)
	equal(t, within(t, 200, func() int { return countRangeSum(r.ints(n, 1<<31-1, 1<<31-1), -100000, 100000) }), 0)
	within(t, 200, func() int { return countRangeSum(r.ints(n, -1<<31, 1<<31-1), -100000, 100000) })
}
