package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, smallestDistancePair([]int{1, 3, 1}, 1), 0)
	equal(t, smallestDistancePair([]int{1, 1, 1}, 2), 0)
	equal(t, smallestDistancePair([]int{1, 6, 1}, 3), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		nums := r.ints(r.between(2, 9), 0, r.pick(3, 30, 1000000))
		var all []int
		for i, x := range nums {
			for _, y := range nums[:i] {
				all = append(all, max(x-y, y-x))
			}
		}
		slices.Sort(all)
		for i, want := range all {
			equal(t, smallestDistancePair(nums, i+1), want, nums, i+1)
		}
	}
}

func TestLarge(t *testing.T) {
	n := 10000
	nums := rising(0, n)
	// n-d pairs have distance d.
	equal(t, within(t, 20, func() int { return smallestDistancePair(nums, n*(n-1)/2) }), n-1)
	equal(t, smallestDistancePair(nums, n-1), 1)
	equal(t, smallestDistancePair(nums, n), 2)
	equal(t, smallestDistancePair([]int{0, 1000000}, 1), 1000000)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
