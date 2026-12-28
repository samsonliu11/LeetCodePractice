package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, canTraverseAllPairs([]int{2, 3, 6}), true)
	equal(t, canTraverseAllPairs([]int{3, 9, 5}), false)
	equal(t, canTraverseAllPairs([]int{4, 3, 12, 8}), true)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	divide := func(a, b int) int {
		for b != 0 {
			a, b = b, a%b
		}
		return a
	}
	for range 4000 {
		nums := r.ints(r.between(1, 7), r.between(1, 2), r.pick(6, 30, 120))
		reached := []int{0}
		seen := make([]bool, len(nums))
		seen[0] = true
		for head := 0; head < len(reached); head++ {
			for j, x := range nums {
				if !seen[j] && divide(nums[reached[head]], x) > 1 {
					seen[j] = true
					reached = append(reached, j)
				}
			}
		}
		equal(t, canTraverseAllPairs(nums), len(reached) == len(nums), nums)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 100000)
	for i := range nums {
		nums[i] = 100000 - i/2*2
		if nums[i] == 0 {
			nums[i] = 2
		}
	}
	equal(t, within(t, 100, func() bool { return canTraverseAllPairs(nums) }), true)
	nums[5] = 99991
	equal(t, within(t, 100, func() bool { return canTraverseAllPairs(nums) }), false)
	equal(t, canTraverseAllPairs([]int{1}), true)
	equal(t, canTraverseAllPairs([]int{1, 1}), false)
	equal(t, canTraverseAllPairs([]int{99991, 99991}), true)
}
