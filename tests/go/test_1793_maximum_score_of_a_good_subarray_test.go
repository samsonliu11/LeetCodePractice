package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumScore([]int{1, 4, 3, 7, 4, 5}, 3), 15)
	equal(t, maximumScore([]int{5, 5, 4, 5, 4, 1, 1, 1}, 0), 20)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		nums, want := r.ints(r.between(1, 12), 1, r.pick(5, 20, 20000)), 0
		k := r.Intn(len(nums))
		for i := 0; i <= k; i++ {
			for j := k; j < len(nums); j++ {
				want = max(want, slices.Min(nums[i:j+1])*(j-i+1))
			}
		}
		equal(t, maximumScore(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 20, func() int { return maximumScore(r.ints(100000, 20000, 20000), 0) }), 2000000000)
}
