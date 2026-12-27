package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumDifference([]int{3, 1, 2}), int64(-1))
	equal(t, minimumDifference([]int{7, 9, 5, 8, 1, 3}), int64(1))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 800; round++ {
		n := r.between(1, 4)
		nums, want := r.ints(3*n, 1, r.pick(5, 100000)), 1<<60
		for mask := range 1 << (3 * n) {
			if bits.OnesCount(uint(mask)) != 2*n {
				continue
			}
			taken, difference := 0, 0
			for i, x := range nums {
				if mask>>i&1 == 1 {
					if taken < n {
						difference += x
					} else {
						difference -= x
					}
					taken++
				}
			}
			want = min(want, difference)
		}
		equal(t, minimumDifference(nums), int64(want), nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, 3*n)
	for i := range nums {
		nums[i] = 100000 - i/3
	}
	equal(t, within(t, 300, func() int64 { return minimumDifference(nums) }), func() int64 {
		// In descending input the best choice drops the first n values.
		sum := 0
		for i := range n {
			sum += nums[n+i] - nums[2*n+i]
		}
		return int64(sum)
	}())
}
