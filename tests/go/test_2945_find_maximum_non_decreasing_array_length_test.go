package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findMaximumLength([]int{5, 2, 2}), 1)
	equal(t, findMaximumLength([]int{1, 2, 3, 4}), 4)
	equal(t, findMaximumLength([]int{4, 3, 2, 6}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums := r.ints(r.between(1, 12), 1, r.pick(3, 10, 100000))
		want := 0
		for mask := range 1 << (len(nums) - 1) {
			last, sum, valid := 0, 0, true
			for i, x := range nums {
				sum += x
				if i == len(nums)-1 || mask>>i&1 == 1 {
					valid = valid && sum >= last
					last, sum = sum, 0
				}
			}
			if valid {
				want = max(want, bits.OnesCount(uint(mask))+1)
			}
		}
		equal(t, findMaximumLength(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 100000
	}
	equal(t, within(t, 30, func() int { return findMaximumLength(nums) }), n)
	for i := range nums {
		nums[i] = n - i
	}
	within(t, 30, func() int { return findMaximumLength(nums) })
	equal(t, findMaximumLength([]int{9}), 1)
}
