package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countMajoritySubarrays([]int{1, 2, 2, 3}, 2), int64(5))
	equal(t, countMajoritySubarrays([]int{1, 1, 1, 1}, 1), int64(10))
	equal(t, countMajoritySubarrays([]int{1, 2, 3}, 4), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums := r.ints(r.between(1, 20), 1, r.between(1, 4))
		target := r.between(1, 4)
		want := int64(0)
		for left := range nums {
			count := 0
			for right := left; right < len(nums); right++ {
				if nums[right] == target {
					count++
				}
				if 2*count > right-left+1 {
					want++
				}
			}
		}
		equal(t, countMajoritySubarrays(nums, target), want, nums, target)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1000000000
	}
	equal(t, within(t, 50, func() int64 { return countMajoritySubarrays(nums, 1000000000) }), int64(n*(n+1)/2))
	equal(t, within(t, 50, func() int64 { return countMajoritySubarrays(nums, 1) }), int64(0))
}
