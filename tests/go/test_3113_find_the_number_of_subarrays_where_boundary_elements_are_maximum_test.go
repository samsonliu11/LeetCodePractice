package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numberOfSubarrays([]int{1, 4, 3, 3, 2}), int64(6))
	equal(t, numberOfSubarrays([]int{3, 3, 3}), int64(6))
	equal(t, numberOfSubarrays([]int{1}), int64(1))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		nums, want := r.ints(r.between(1, 12), 1, r.between(1, 6)), int64(0)
		for i := range nums {
			for j := i; j < len(nums); j++ {
				if most := slices.Max(nums[i : j+1]); nums[i] == most && nums[j] == most {
					want++
				}
			}
		}
		equal(t, numberOfSubarrays(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1000000000
	}
	equal(t, within(t, 10, func() int64 { return numberOfSubarrays(nums) }), int64(5000050000))
	equal(t, numberOfSubarrays(rising(1, n)), int64(n))
	for i := range nums {
		nums[i] = 1 + i%2
	}
	equal(t, numberOfSubarrays(nums), int64(n/2+n/2*(n/2+1)/2))
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
