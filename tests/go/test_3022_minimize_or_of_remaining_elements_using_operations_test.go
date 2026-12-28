package solution

import (
	"math"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minOrAfterOperations([]int{3, 5, 3, 2, 7}, 2), 3)
	equal(t, minOrAfterOperations([]int{7, 3, 15, 14, 2, 8}, 4), 2)
	equal(t, minOrAfterOperations([]int{10, 7, 10, 3, 9, 14, 9, 4}, 1), 15)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2500 {
		nums := r.ints(r.between(1, 9), 0, r.pick(7, 31, 1<<30-1))
		k, want := r.Intn(len(nums)), math.MaxInt
		// Bit i of mask merges elements i and i+1.
		for mask := range 1 << (len(nums) - 1) {
			if bits.OnesCount(uint(mask)) > k {
				continue
			}
			or, value := 0, 1<<30-1
			for i, x := range nums {
				value &= x
				if i == len(nums)-1 || mask>>i&1 == 0 {
					or |= value
					value = 1<<30 - 1
				}
			}
			want = min(want, or)
		}
		equal(t, minOrAfterOperations(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1<<30 - 1 - 1<<(i%30)
	}
	equal(t, within(t, 50, func() int { return minOrAfterOperations(nums, n-1) }), 0)
	equal(t, within(t, 50, func() int { return minOrAfterOperations(nums, 0) }), 1<<30-1)
}
