package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumSum([]int{4, 1, -5, 2}, 2, 1, 3), int64(7))
	equal(t, maximumSum([]int{1, 0, 3, 4}, 2, 1, 2), int64(8))
	equal(t, maximumSum([]int{-1, 7, -4}, 1, 2, 3), int64(6))
	equal(t, maximumSum([]int{-3, -4, -1}, 2, 1, 2), int64(-1))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		n, limit := r.between(1, 12), r.pick(2, 10, 100000)
		nums, m, high := r.ints(n, -limit, limit), r.between(1, n), r.between(1, n)
		if r.Intn(8) == 0 {
			nums = r.ints(n, -limit, 0)
		}
		low := r.between(1, high)
		// best[c][i] uses exactly c subarrays within the first i numbers.
		const none = math.MinInt / 2
		want := none
		previous := make([]int, n+1)
		for range m {
			current := make([]int, n+1)
			for i := range current {
				current[i] = none
				if i > 0 {
					current[i] = current[i-1]
				}
				sum := 0
				for size := 1; size <= min(i, high); size++ {
					sum += nums[i-size]
					if size >= low {
						current[i] = max(current[i], previous[i-size]+sum)
					}
				}
			}
			want = max(want, current[n])
			previous = current
		}
		equal(t, maximumSum(nums, m, low, high), int64(want), nums, m, low, high)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 100000 - i%2*200000
	}
	equal(t, within(t, 150, func() int64 { return maximumSum(nums, 1000, 1, n) }), int64(100000000))
	equal(t, within(t, 150, func() int64 { return maximumSum(nums, n, 1, 1) }), int64(5000000000))
	for i := range nums {
		nums[i] = 100000
	}
	equal(t, maximumSum(nums, 1, 1, n), int64(10000000000))
	equal(t, within(t, 150, func() int64 { return maximumSum(nums, 3, 1, 1000) }), int64(300000000))
	for i := range nums {
		nums[i] = -100000
	}
	equal(t, maximumSum(nums, n, n/2, n), int64(-5000000000))
}
