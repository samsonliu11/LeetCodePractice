package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, constrainedSubsetSum([]int{10, 2, -10, 5, 20}, 2), 37)
	equal(t, constrainedSubsetSum([]int{-1, -2, -3}, 1), -1)
	equal(t, constrainedSubsetSum([]int{10, -2, -10, -5, 20}, 2), 23)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		nums := r.ints(r.between(1, 11), -r.pick(5, 10000), 5)
		k, want := r.between(1, len(nums)), math.MinInt
		for mask := 1; mask < 1<<len(nums); mask++ {
			sum, last, valid := 0, -1, true
			for i, x := range nums {
				if mask>>i&1 == 1 {
					valid = valid && (last < 0 || i-last <= k)
					sum += x
					last = i
				}
			}
			if valid {
				want = max(want, sum)
			}
		}
		equal(t, constrainedSubsetSum(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 50, func() int { return constrainedSubsetSum(r.ints(100000, 10000, 10000), 1) }), 1000000000)
	equal(t, constrainedSubsetSum(r.ints(100000, -10000, -10000), 100000), -10000)
	within(t, 50, func() int { return constrainedSubsetSum(r.ints(100000, -10000, 10000), 50000) })
}
