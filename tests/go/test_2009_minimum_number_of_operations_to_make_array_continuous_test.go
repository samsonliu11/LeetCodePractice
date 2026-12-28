package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minOperations([]int{4, 2, 5, 3}), 0)
	equal(t, minOperations([]int{1, 2, 3, 5, 6}), 1)
	equal(t, minOperations([]int{1, 10, 100, 1000}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		nums := r.ints(r.between(1, 9), 1, r.pick(5, 12, 30))
		want := len(nums)
		for start := -10; start <= 30; start++ {
			kept := 0
			for x := start; x < start+len(nums); x++ {
				if slices.Contains(nums, x) {
					kept++
				}
			}
			want = min(want, len(nums)-kept)
		}
		equal(t, minOperations(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 10000*i + 1
	}
	equal(t, within(t, 50, func() int { return minOperations(nums) }), n-10)
	for i := range nums {
		nums[i] = 1000000000
	}
	equal(t, minOperations(nums), n-1)
	equal(t, minOperations(rising(0, n)), 0)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
