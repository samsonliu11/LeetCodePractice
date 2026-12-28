package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumScore([]int{1, 2, 3, 3}, 2), int64(3))
	equal(t, maximumScore([]int{1, 2, 3, 3}, 1), int64(2))
	equal(t, maximumScore([]int{1, 2, 3, 3}, 4), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		n := r.between(1, 8)
		nums, k, want := r.ints(n, 1, r.pick(4, 12, 1000000000)), r.between(1, n), 0
		// Bit i starts a part at element i; parts continue cyclically.
		for cuts := 1; cuts < 1<<n; cuts++ {
			if bits.OnesCount(uint(cuts)) > k {
				continue
			}
			score := 0
			for i := range n {
				if cuts>>i&1 == 0 {
					continue
				}
				low, high := nums[i], nums[i]
				for j := (i + 1) % n; cuts>>j&1 == 0; j = (j + 1) % n {
					low, high = min(low, nums[j]), max(high, nums[j])
				}
				score += high - low
			}
			want = max(want, score)
		}
		equal(t, maximumScore(nums, k), int64(want), nums, k)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 1000)
	for i := range nums {
		nums[i] = 1 + 999999999*(i%2)
	}
	equal(t, within(t, 50, func() int64 { return maximumScore(nums, 1000) }), int64(500*999999999))
	equal(t, within(t, 50, func() int64 { return maximumScore(nums, 499) }), int64(499*999999999))
	equal(t, maximumScore([]int{7}, 1), int64(0))
}
