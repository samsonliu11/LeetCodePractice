package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxValue([]int{2, 6, 7}, 1), 5)
	equal(t, maxValue([]int{4, 2, 5, 6, 7}, 2), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 700 {
		nums := r.ints(r.between(2, 10), 1, r.pick(3, 15, 127))
		k, want := r.between(1, len(nums)/2), 0
		for mask := range 1 << len(nums) {
			if bits.OnesCount(uint(mask)) != 2*k {
				continue
			}
			var halves [2]int
			taken := 0
			for i, x := range nums {
				if mask>>i&1 == 1 {
					halves[taken/k] |= x
					taken++
				}
			}
			want = max(want, halves[0]^halves[1])
		}
		equal(t, maxValue(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 400)
	for i := range nums {
		nums[i] = 1
		if i >= 200 {
			nums[i] = 126
		}
	}
	equal(t, within(t, 50, func() int { return maxValue(nums, 200) }), 127)
	equal(t, within(t, 50, func() int { return maxValue(nums, 199) }), 127)
	for i := range nums {
		nums[i] = 127
	}
	equal(t, within(t, 50, func() int { return maxValue(nums, 1) }), 0)
}
