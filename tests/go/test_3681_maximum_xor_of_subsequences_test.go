package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxXorSubsequences([]int{1, 2, 3}), 3)
	equal(t, maxXorSubsequences([]int{5, 2}), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		nums, want := r.ints(r.between(2, 6), 0, r.pick(7, 40, 1000000000)), 0
		xors := make([]int, 1<<len(nums))
		for mask := range xors {
			for i, x := range nums {
				if mask>>i&1 == 1 {
					xors[mask] ^= x
				}
			}
		}
		for _, x := range xors {
			for _, y := range xors {
				want = max(want, x^y)
			}
		}
		equal(t, maxXorSubsequences(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	equal(t, maxXorSubsequences(nums), 0)
	for i := range nums {
		nums[i] = 1 << (i % 30)
	}
	equal(t, within(t, 20, func() int { return maxXorSubsequences(nums) }), 1<<30-1)
	for i := range nums {
		nums[i] = 1000000000
	}
	equal(t, maxXorSubsequences(nums), 1000000000)
}
