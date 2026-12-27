package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumDeviation([]int{1, 2, 3, 4}), 1)
	equal(t, minimumDeviation([]int{4, 1, 5, 20, 3}), 3)
	equal(t, minimumDeviation([]int{2, 10, 8}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		nums, want := r.ints(r.between(2, 5), 1, r.pick(6, 24, 100)), 1<<60
		var choose func(i, low, high int)
		choose = func(i, low, high int) {
			if i == len(nums) {
				want = min(want, high-low)
				return
			}
			x := nums[i]
			if x%2 == 1 {
				x *= 2
			}
			for ; ; x /= 2 {
				choose(i+1, min(low, x), max(high, x))
				if x%2 == 1 {
					return
				}
			}
		}
		choose(0, 1<<60, 0)
		equal(t, minimumDeviation(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	powers := r.ints(50000, 1<<29, 1<<29)
	equal(t, within(t, 1000, func() int { return minimumDeviation(powers) }), 0)
	equal(t, minimumDeviation([]int{1, 1000000000}), 1953125-2)
}
