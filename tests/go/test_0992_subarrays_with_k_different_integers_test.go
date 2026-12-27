package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, subarraysWithKDistinct([]int{1, 2, 1, 2, 3}, 2), 7)
	equal(t, subarraysWithKDistinct([]int{1, 2, 1, 3, 4}, 3), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		n := r.between(1, 14)
		nums, k, want := r.ints(n, 1, r.between(1, n)), r.between(1, n), 0
		for i := range nums {
			seen := map[int]bool{}
			for _, x := range nums[i:] {
				if seen[x] = true; len(seen) == k {
					want++
				}
			}
		}
		equal(t, subarraysWithKDistinct(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 20000
	r := newRandom()
	equal(t, within(t, 20, func() int { return subarraysWithKDistinct(r.ints(n, 1, 1), 1) }), n*(n+1)/2)
	nums := make([]int, n)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 20, func() int { return subarraysWithKDistinct(nums, 100) }), n-99)
}
