package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, sumImbalanceNumbers([]int{2, 3, 1, 4}), 3)
	equal(t, sumImbalanceNumbers([]int{1, 3, 3, 3, 5}), 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 12)
		nums, want := r.ints(n, 1, r.between(1, n)), 0
		for i := range nums {
			for j := i; j < n; j++ {
				row := sorted(nums[i : j+1])
				for k := 1; k < len(row); k++ {
					if row[k]-row[k-1] > 1 {
						want++
					}
				}
			}
		}
		equal(t, sumImbalanceNumbers(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 1000)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 5, func() int { return sumImbalanceNumbers(nums) }), 0)
	for i := range nums {
		nums[i] = 1 + 999*(i%2)
	}
	// All subarrays with at least two elements have one gap.
	equal(t, sumImbalanceNumbers(nums), 499500)
}
