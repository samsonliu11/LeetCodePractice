package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countSubarrays([]int{2, 1, 4, 3, 5}, int64(10)), int64(6))
	equal(t, countSubarrays([]int{1, 1, 1}, int64(5)), int64(5))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 4000; round++ {
		nums, k, want := r.ints(r.between(1, 14), 1, r.pick(4, 30)), r.between(1, 500), int64(0)
		for i := range nums {
			sum := 0
			for j := i; j < len(nums); j++ {
				if sum += nums[j]; sum*(j-i+1) < k {
					want++
				}
			}
		}
		equal(t, countSubarrays(nums, int64(k)), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := newRandom().ints(n, 100000, 100000)
	equal(t, within(t, 20, func() int64 { return countSubarrays(nums, 1000000000000000) }), int64(n*(n+1)/2-1))
	equal(t, countSubarrays(nums, 1), int64(0))
}
