package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfArithmeticSlices([]int{2, 4, 6, 8, 10}), 7)
	equal(t, numberOfArithmeticSlices([]int{7, 7, 7, 7, 7}), 16)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		nums, want := r.ints(r.between(1, 11), -r.pick(1, 4, 1<<31), 4), 0
		for mask := range 1 << len(nums) {
			var chosen []int
			for i, x := range nums {
				if mask>>i&1 == 1 {
					chosen = append(chosen, x)
				}
			}
			valid := len(chosen) > 2
			for i := 2; i < len(chosen); i++ {
				valid = valid && chosen[i]-chosen[i-1] == chosen[1]-chosen[0]
			}
			if valid {
				want++
			}
		}
		equal(t, numberOfArithmeticSlices(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(1000, -1<<31, 1<<31-1)
	within(t, 1000, func() int { return numberOfArithmeticSlices(nums) })
	equal(t, numberOfArithmeticSlices(r.ints(30, 5, 5)), 1<<30-1-30-435)
}
