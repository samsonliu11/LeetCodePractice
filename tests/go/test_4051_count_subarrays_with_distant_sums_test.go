package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, distantSubarrays([]int{1, 2, 1}, 4, 1), int64(5))
	equal(t, distantSubarrays([]int{2, -1, 3}, 2, 2), int64(2))
	equal(t, distantSubarrays([]int{-3, 1, 2}, 0, 3), int64(2))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		limit := r.pick(3, 20, 1000000000)
		nums := r.ints(r.between(1, 14), -limit, limit)
		goal, k := r.between(-limit, limit), r.between(0, r.between(0, limit))
		want := int64(0)
		for left := range nums {
			sum := 0
			for _, x := range nums[left:] {
				sum += x
				if max(sum-goal, goal-sum) >= k {
					want++
				}
			}
		}
		equal(t, distantSubarrays(nums, goal, k), want, nums, goal, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	equal(t, within(t, 150, func() int64 { return distantSubarrays(nums, 0, 1) }), int64(0))
	equal(t, distantSubarrays(nums, 0, 0), int64(n*(n+1)/2))
	for i := range nums {
		nums[i] = -1000000000
	}
	// Only single elements are closer than 10^9 to -10^9.
	equal(t, within(t, 150, func() int64 { return distantSubarrays(nums, -1000000000, 1000000000) }), int64(n*(n-1)/2))
}
