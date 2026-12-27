package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minInversionCount([]int{3, 1, 2, 5, 4}, 3), int64(0))
	equal(t, minInversionCount([]int{5, 3, 2, 1}, 4), int64(6))
	equal(t, minInversionCount([]int{2, 1}, 1), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		nums := r.ints(r.between(1, 12), 1, r.pick(3, 1000000000))
		k, want := r.between(1, len(nums)), 1<<30
		for start := 0; start+k <= len(nums); start++ {
			count := 0
			for j := start; j < start+k; j++ {
				for i := start; i < j; i++ {
					if nums[i] > nums[j] {
						count++
					}
				}
			}
			want = min(want, count)
		}
		equal(t, minInversionCount(nums, k), int64(want), nums, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1000000000 - i
	}
	equal(t, within(t, 300, func() int64 { return minInversionCount(nums, n) }), int64(n)*(n-1)/2)
	equal(t, within(t, 300, func() int64 { return minInversionCount(nums, n/2) }), int64(n/2)*(n/2-1)/2)
}
