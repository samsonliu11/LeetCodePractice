package solution

import (
	"slices"
	"testing"
)

// sizes lists all valid answers by definition, since any of them is accepted.
func sizes(nums []int, threshold int) []int {
	valid := []int{}
	for size := 1; size <= len(nums); size++ {
		for i := 0; i+size <= len(nums); i++ {
			if slices.Min(nums[i:i+size])*size > threshold {
				valid = append(valid, size)
				break
			}
		}
	}
	if len(valid) == 0 {
		return []int{-1}
	}
	return valid
}

func check(t *testing.T, nums []int, threshold int) {
	t.Helper()
	got := validSubarraySize(nums, threshold)
	ok(t, slices.Contains(sizes(nums, threshold), got), nums, threshold, got)
}

func TestExamples(t *testing.T) {
	equal(t, validSubarraySize([]int{1, 3, 4, 3, 1}, 6), 3)
	check(t, []int{6, 5, 6, 5, 8}, 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 5000; round++ {
		top := r.pick(5, 20, 1000000000)
		check(t, r.ints(r.between(1, 12), 1, top), r.between(1, min(1000000000, 4*top)))
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 20, func() int { return validSubarraySize(r.ints(100000, 1, 1), 99999) }), 100000)
	equal(t, validSubarraySize(r.ints(100000, 1, 1), 100000), -1)
}
