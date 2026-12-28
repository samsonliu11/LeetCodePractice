package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, reversePairs([]int{1, 3, 2, 3, 1}), 2)
	equal(t, reversePairs([]int{2, 4, 3, 5, 1}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		limit := r.pick(2, 10, 1<<31-1)
		nums := r.ints(r.between(1, 20), -limit-1, limit)
		want := 0
		for i := range nums {
			for j := range i {
				if nums[j] > 2*nums[i] {
					want++
				}
			}
		}
		input := slices.Clone(nums)
		equal(t, reversePairs(nums), want, nums)
		equal(t, nums, input)
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	falling := make([]int, n)
	for i := range falling {
		falling[i] = -i
	}
	// -a > -2b holds for a < 2b, which every earlier a < b satisfies.
	equal(t, within(t, 100, func() int { return reversePairs(falling) }), n*(n-1)/2)
	for i := range falling {
		falling[i] = 1<<31 - 1
	}
	equal(t, within(t, 100, func() int { return reversePairs(falling) }), 0)
}
