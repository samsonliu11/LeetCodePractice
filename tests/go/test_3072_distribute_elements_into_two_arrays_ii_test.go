package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, resultArray([]int{2, 1, 3, 3}), []int{2, 3, 1, 3})
	equal(t, resultArray([]int{5, 14, 3, 1, 2}), []int{5, 3, 1, 2, 14})
	equal(t, resultArray([]int{3, 3, 3, 3}), []int{3, 3, 3, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		nums := r.ints(r.between(3, 15), 1, r.pick(3, 10, 1000000000))
		first, second := []int{nums[0]}, []int{nums[1]}
		for _, x := range nums[2:] {
			balance := 0
			for _, y := range first {
				if y > x {
					balance++
				}
			}
			for _, y := range second {
				if y > x {
					balance--
				}
			}
			if balance == 0 {
				balance = len(second) - len(first)
			}
			if balance >= 0 {
				first = append(first, x)
			} else {
				second = append(second, x)
			}
		}
		equal(t, resultArray(nums), append(first, second...), nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(100000, 1, 1000000000)
	equal(t, sorted(within(t, 500, func() []int { return resultArray(nums) })), sorted(nums))
}
