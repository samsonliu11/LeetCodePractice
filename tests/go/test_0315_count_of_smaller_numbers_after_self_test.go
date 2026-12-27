package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countSmaller([]int{5, 2, 6, 1}), []int{2, 1, 1, 0})
	equal(t, countSmaller([]int{-1}), []int{0})
	equal(t, countSmaller([]int{-1, -1}), []int{0, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		top := r.pick(2, 9, 10000)
		nums := r.ints(r.between(1, 15), -top, top)
		want := make([]int, len(nums))
		for i, x := range nums {
			for _, y := range nums[i:] {
				if y < x {
					want[i]++
				}
			}
		}
		equal(t, countSmaller(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 10000 - i/5
	}
	got := within(t, 200, func() []int { return countSmaller(nums) })
	equal(t, []int{got[0], got[n-1]}, []int{n - 5, 0})
}
