package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxSumOfThreeSubarrays([]int{1, 2, 1, 2, 6, 7, 5, 1}, 2), []int{0, 3, 5})
	equal(t, maxSumOfThreeSubarrays([]int{1, 2, 1, 2, 1, 2, 1, 2, 1}, 2), []int{0, 2, 4})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		nums := r.ints(r.between(3, 13), 1, r.pick(2, 5, 65535))
		k := r.between(1, len(nums)/3)
		sum := func(i int) int {
			total := 0
			for _, x := range nums[i : i+k] {
				total += x
			}
			return total
		}
		var want []int
		best := 0
		for a := 0; a+3*k <= len(nums); a++ {
			for b := a + k; b+2*k <= len(nums); b++ {
				for c := b + k; c+k <= len(nums); c++ {
					if total := sum(a) + sum(b) + sum(c); total > best {
						want, best = []int{a, b, c}, total
					}
				}
			}
		}
		equal(t, maxSumOfThreeSubarrays(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 20000)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 50, func() []int { return maxSumOfThreeSubarrays(nums, 1) }), []int{19997, 19998, 19999})
	equal(t, within(t, 50, func() []int { return maxSumOfThreeSubarrays(nums, 6666) }), []int{2, 6668, 13334})
}
