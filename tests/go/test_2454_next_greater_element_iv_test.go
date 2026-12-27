package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, secondGreaterElement([]int{2, 4, 0, 9, 6}), []int{9, 6, 6, -1, -1})
	equal(t, secondGreaterElement([]int{3, 3}), []int{-1, -1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		nums := r.ints(r.between(1, 14), 0, r.pick(4, 12, 1000000000))
		want := make([]int, len(nums))
		for i, x := range nums {
			want[i] = -1
			greater := 0
			for _, y := range nums[i+1:] {
				if y > x {
					if greater++; greater == 2 {
						want[i] = y
						break
					}
				}
			}
		}
		kept := slices.Clone(nums)
		equal(t, secondGreaterElement(nums), want, nums)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = n - i
	}
	nums[n-2], nums[n-1] = 1000000000, 1000000000
	got := within(t, 100, func() []int { return secondGreaterElement(nums) })
	equal(t, got[0], 1000000000)
	equal(t, got[n-3], 1000000000)
	equal(t, got[n-2:], []int{-1, -1})
}
