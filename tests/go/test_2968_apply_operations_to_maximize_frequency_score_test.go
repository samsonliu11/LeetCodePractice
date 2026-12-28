package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxFrequencyScore([]int{1, 2, 6, 4}, int64(3)), 3)
	equal(t, maxFrequencyScore([]int{1, 4, 4, 2, 4}, int64(0)), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums := r.ints(r.between(1, 9), 1, r.pick(5, 30))
		k, want := r.between(0, 40), 0
		for target := 1; target <= 30; target++ {
			costs := make([]int, len(nums))
			for i, x := range nums {
				costs[i] = max(x-target, target-x)
			}
			slices.Sort(costs)
			left, score := k, 0
			for _, cost := range costs {
				if left -= cost; left >= 0 {
					score++
				}
			}
			want = max(want, score)
		}
		equal(t, maxFrequencyScore(nums, int64(k)), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1 + 999999999*(i%2)
	}
	equal(t, within(t, 60, func() int { return maxFrequencyScore(nums, 49999999950000) }), n)
	equal(t, within(t, 60, func() int { return maxFrequencyScore(nums, 49999999949999) }), n-1)
	equal(t, maxFrequencyScore(nums, 0), n/2)
}
