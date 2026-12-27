package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minDifference([]int{1, 2, -1, 10, 8}), 4)
	equal(t, minDifference([]int{-1, -1, -1}), 0)
	equal(t, minDifference([]int{-1, 10, -1, 8}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		nums := r.ints(r.between(2, 8), 1, 10)
		for i := range nums {
			if r.Intn(2) == 0 {
				nums[i] = -1
			}
		}
		want := 100
		for x := 1; x <= 10; x++ {
			for y := x; y <= 10; y++ {
				// The two running values are the best maxima with the last element set to x or y.
				state := map[int]int{}
				for i, v := range nums {
					next := map[int]int{}
					options := []int{v}
					if v < 0 {
						options = []int{x, y}
					}
					for _, o := range options {
						next[o] = 100
						if i == 0 {
							next[o] = 0
						}
						for p, worst := range state {
							next[o] = min(next[o], max(worst, o-p, p-o))
						}
					}
					state = next
				}
				for _, worst := range state {
					want = min(want, worst)
				}
			}
		}
		equal(t, minDifference(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := newRandom().ints(n, -1, -1)
	equal(t, within(t, 200, func() int { return minDifference(nums) }), 0)
	nums[0], nums[n-1] = 1, 1000000000
	equal(t, within(t, 200, func() int { return minDifference(nums) }), 333333333)
	for i := range nums {
		nums[i] = []int{1, -1, 1000000000, -1}[i%4]
	}
	equal(t, within(t, 200, func() int { return minDifference(nums) }), 500000000)
}
