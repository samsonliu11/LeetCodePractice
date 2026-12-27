package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxBalancedSubsequenceSum([]int{3, 3, 5, 6}), int64(14))
	equal(t, maxBalancedSubsequenceSum([]int{5, -1, -3, 8}), int64(13))
	equal(t, maxBalancedSubsequenceSum([]int{-2, -1}), int64(-1))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		top := r.pick(4, 12, 1000000000)
		nums, want := r.ints(r.between(1, 11), -top, top), -1<<60
		for mask := 1; mask < 1<<len(nums); mask++ {
			sum, last, balanced := 0, -1, true
			for i, x := range nums {
				if mask>>i&1 == 1 {
					balanced = balanced && (last < 0 || x-nums[last] >= i-last)
					sum += x
					last = i
				}
			}
			if balanced {
				want = max(want, sum)
			}
		}
		equal(t, maxBalancedSubsequenceSum(nums), int64(want), nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	want := int64(0)
	for i := range nums {
		nums[i] = 999900000 + i
		want += int64(nums[i])
	}
	equal(t, within(t, 200, func() int64 { return maxBalancedSubsequenceSum(nums) }), want)
}
