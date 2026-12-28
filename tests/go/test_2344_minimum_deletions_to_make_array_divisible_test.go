package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minOperations([]int{2, 3, 2, 4, 3}, []int{9, 6, 9, 3, 15}), 2)
	equal(t, minOperations([]int{4, 3, 6}, []int{8, 2, 6, 10}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums, divide := r.ints(r.between(1, 8), 1, 12), r.ints(r.between(1, 4), 1, 6)
		factor := r.between(1, 12)
		for i := range divide {
			divide[i] *= factor
		}
		want := -1
		for i, x := range sorted(nums) {
			fits := true
			for _, y := range divide {
				fits = fits && y%x == 0
			}
			if fits {
				want = i
				break
			}
		}
		equal(t, minOperations(nums, divide), want, nums, divide)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, divide := make([]int, n), make([]int, n)
	for i := range nums {
		nums[i], divide[i] = 999999999, 1000000000
	}
	nums[n-1] = 1000000000
	equal(t, within(t, 20, func() int { return minOperations(nums, divide) }), n-1)
	divide[0] = 999999998
	equal(t, minOperations(nums, divide), -1)
}
