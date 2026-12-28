package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxFrequency([]int{1, 4, 5}, 1, 2), 2)
	equal(t, maxFrequency([]int{5, 11, 20, 20}, 5, 1), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		nums := r.ints(r.between(1, 9), 1, r.pick(4, 25))
		k, operations, want := r.between(0, 8), r.between(0, len(nums)), 0
		for target := -8; target <= 33; target++ {
			same, close := 0, 0
			for _, x := range nums {
				if x == target {
					same++
				} else if x-target <= k && target-x <= k {
					close++
				}
			}
			want = max(want, same+min(close, operations))
		}
		equal(t, maxFrequency(nums, k, operations), want, nums, k, operations)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 10000*i + 1
	}
	equal(t, within(t, 50, func() int { return maxFrequency(nums, 1000000000, n) }), n)
	equal(t, maxFrequency(nums, 1000000000, 0), 1)
	equal(t, maxFrequency(nums, 5000, n), 2)
	equal(t, maxFrequency(nums, 4999, n), 1)
}
