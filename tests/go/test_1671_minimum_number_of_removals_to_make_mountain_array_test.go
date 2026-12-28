package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumMountainRemovals([]int{1, 3, 1}), 0)
	equal(t, minimumMountainRemovals([]int{2, 1, 1, 5, 6, 2, 3, 1}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		nums := r.ints(r.between(3, 11), 1, r.pick(3, 8, 1000000000))
		longest := 0
		for mask := range 1 << len(nums) {
			var kept []int
			for i, x := range nums {
				if mask>>i&1 == 1 {
					kept = append(kept, x)
				}
			}
			i := 0
			for i+1 < len(kept) && kept[i] < kept[i+1] {
				i++
			}
			peak := i
			for i+1 < len(kept) && kept[i] > kept[i+1] {
				i++
			}
			if len(kept) >= 3 && peak > 0 && peak < len(kept)-1 && i == len(kept)-1 {
				longest = max(longest, len(kept))
			}
		}
		if longest > 0 {
			equal(t, minimumMountainRemovals(nums), len(nums)-longest, nums)
		}
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 1000)
	for i := range nums {
		nums[i] = min(i, 999-i) + 1
	}
	equal(t, within(t, 20, func() int { return minimumMountainRemovals(nums) }), 1)
}
