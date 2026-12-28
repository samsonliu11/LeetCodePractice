package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxValueAfterReverse([]int{2, 3, 1, 5, 4}), 10)
	equal(t, maxValueAfterReverse([]int{2, 4, 9, 24, 2, 1, 10}), 68)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums := r.ints(r.between(2, 9), -9, 9)
		want := 0
		for i := range nums {
			for j := i + 1; j <= len(nums); j++ {
				row := slices.Clone(nums)
				slices.Reverse(row[i:j])
				value := 0
				for k := 1; k < len(row); k++ {
					value += max(row[k]-row[k-1], row[k-1]-row[k])
				}
				want = max(want, value)
			}
		}
		equal(t, maxValueAfterReverse(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 30000)
	for i := range nums {
		nums[i] = 1000 * (i % 2)
	}
	equal(t, within(t, 5, func() int { return maxValueAfterReverse(nums) }), 29999*1000)
	// Reversing between the first and the last edge gains twice their gap.
	equal(t, maxValueAfterReverse(rising(0, 30000)), 29999+2*29997)
	equal(t, maxValueAfterReverse([]int{-100000, 100000}), 200000)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
