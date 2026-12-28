package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, medianOfUniquenessArray([]int{1, 2, 3}), 1)
	equal(t, medianOfUniquenessArray([]int{3, 4, 3, 4, 5}), 2)
	equal(t, medianOfUniquenessArray([]int{4, 3, 5, 4}), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		nums := r.ints(r.between(1, 14), 1, r.between(1, 14))
		var all []int
		for i := range nums {
			seen := map[int]bool{}
			for _, x := range nums[i:] {
				seen[x] = true
				all = append(all, len(seen))
			}
		}
		slices.Sort(all)
		equal(t, medianOfUniquenessArray(nums), all[(len(all)-1)/2], nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := rising(1, n)
	// All lengths up to L cover L*n - L(L-1)/2 of the n(n+1)/2 subarrays.
	want := 1
	for want*n-want*(want-1)/2 < (n*(n+1)/2+1)/2 {
		want++
	}
	equal(t, within(t, 100, func() int { return medianOfUniquenessArray(nums) }), want)
	for i := range nums {
		nums[i] = 100000 - i%2
	}
	equal(t, within(t, 100, func() int { return medianOfUniquenessArray(nums) }), 2)
	equal(t, medianOfUniquenessArray(nums[:1]), 1)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
