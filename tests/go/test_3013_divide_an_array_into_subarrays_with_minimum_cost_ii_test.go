package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumCost([]int{1, 3, 2, 6, 4, 2}, 3, 3), int64(5))
	equal(t, minimumCost([]int{10, 1, 2, 2, 2, 1}, 4, 3), int64(15))
	equal(t, minimumCost([]int{10, 8, 18, 9}, 3, 1), int64(36))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(3, 10)
		k := r.between(3, n)
		dist := r.between(k-2, n-2)
		nums, want := r.ints(n, 1, r.pick(4, 1000000000)), 1<<60
		for mask := range 1 << n {
			if mask&1 == 0 && bits.OnesCount(uint(mask)) == k-1 && bits.Len(uint(mask))-1-bits.TrailingZeros(uint(mask)) <= dist {
				sum := nums[0]
				for i, x := range nums {
					sum += x * (mask >> i & 1)
				}
				want = min(want, sum)
			}
		}
		equal(t, minimumCost(nums, k, dist), int64(want), nums, k, dist)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	nums := r.ints(n, 1000000000, 1000000000)
	equal(t, within(t, 300, func() int64 { return minimumCost(nums, n, n-2) }), int64(n*1000000000))
	equal(t, within(t, 300, func() int64 { return minimumCost(nums, 3, 1) }), int64(3000000000))
	mixed := r.ints(n, 1, 1000000000)
	within(t, 300, func() int64 { return minimumCost(mixed, 25000, 50000) })
}
