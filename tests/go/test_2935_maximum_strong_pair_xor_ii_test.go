package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumStrongPairXor([]int{1, 2, 3, 4, 5}), 7)
	equal(t, maximumStrongPairXor([]int{10, 100}), 0)
	equal(t, maximumStrongPairXor([]int{500, 520, 2500, 3000}), 1020)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		nums, want := r.ints(r.between(1, 10), 1, r.pick(4, 40, 1<<20-1)), 0
		for _, x := range nums {
			for _, y := range nums {
				if max(x-y, y-x) <= min(x, y) {
					want = max(want, x^y)
				}
			}
		}
		kept := slices.Clone(nums)
		equal(t, maximumStrongPairXor(nums), want, nums)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(50000, 1, 1<<20-1)
	within(t, 200, func() int { return maximumStrongPairXor(nums) })
	equal(t, within(t, 200, func() int { return maximumStrongPairXor(r.ints(50000, 7, 7)) }), 0)
	nums[0], nums[1] = 1<<19, 1<<19-1
	equal(t, maximumStrongPairXor(nums), 1<<20-1)
}
