package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, incremovableSubarrayCount([]int{1, 2, 3, 4}), int64(10))
	equal(t, incremovableSubarrayCount([]int{6, 5, 7, 8}), int64(7))
	equal(t, incremovableSubarrayCount([]int{8, 7, 6, 6}), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		nums := r.ints(r.between(1, 9), 1, r.pick(3, 9, 30))
		want := int64(0)
		for i := range nums {
			for j := i + 1; j <= len(nums); j++ {
				row, valid := append(slices.Clone(nums[:i]), nums[j:]...), true
				for k := 1; k < len(row); k++ {
					valid = valid && row[k-1] < row[k]
				}
				if valid {
					want++
				}
			}
		}
		equal(t, incremovableSubarrayCount(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := rising(1, n)
	equal(t, within(t, 5, func() int64 { return incremovableSubarrayCount(nums) }), int64(5000050000))
	slices.Reverse(nums)
	equal(t, incremovableSubarrayCount(nums), int64(3))
	// Two increasing halves with equal values: suffix value v follows v-1 prefix values.
	for i := range nums {
		nums[i] = i%(n/2) + 1
	}
	half := n / 2
	equal(t, within(t, 5, func() int64 { return incremovableSubarrayCount(nums) }), int64(half+1+half*(half+1)/2))
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
