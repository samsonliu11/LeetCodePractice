package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxSubarraySum([]int{-3, 2, -2, -1, 3, -2, 3}), 7)
	equal(t, maxSubarraySum([]int{1, 2, 3, 4}), 10)
	equal(t, maxSubarraySum([]int{-5}), -5)
	equal(t, maxSubarraySum([]int{-5, -5}), -5)
	equal(t, maxSubarraySum([]int{-5, 0, -5}), 0)
	equal(t, maxSubarraySum([]int{4, -1, -2, -1, 4}), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 20000 {
		limit := r.pick(1, 3, 6, 1000000)
		nums := r.ints(r.between(1, 14), -limit, r.pick(-1, 1, limit))
		// The value past the limit removes nothing.
		want := -1 << 60
		for _, x := range append([]int{limit + 1}, nums...) {
			for i := range nums {
				sum, kept := 0, false
				for _, y := range nums[i:] {
					if y != x {
						sum, kept = sum+y, true
					}
					if kept {
						want = max(want, sum)
					}
				}
			}
		}
		equal(t, maxSubarraySum(nums), int64(want), nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1000000
	}
	equal(t, within(t, 100, func() int64 { return maxSubarraySum(nums) }), 100000000000)
	for i := 1; i < n; i += 2 {
		nums[i] = -1000000
	}
	equal(t, within(t, 100, func() int64 { return maxSubarraySum(nums) }), 50000000000)
	// Distinct negative values: stop before the last one and remove the next largest drop.
	for i := 1; i < n; i += 2 {
		nums[i] = -i
	}
	total := 0
	for _, x := range nums {
		total += x
	}
	equal(t, within(t, 100, func() int64 { return maxSubarraySum(nums) }), int64(total+(n-1)+(n-3)))
	within(t, 100, func() int64 { return maxSubarraySum(r.ints(n, -1000000, 1000000)) })
}
