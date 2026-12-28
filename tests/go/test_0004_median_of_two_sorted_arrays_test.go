package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, findMedianSortedArrays([]int{1, 3}, []int{2}), 2.0)
	equal(t, findMedianSortedArrays([]int{1, 2}, []int{3, 4}), 2.5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		m := r.between(0, 7)
		a, b := sorted(r.ints(m, -9, 9)), sorted(r.ints(r.between(max(0, 1-m), 7), -9, 9))
		all := sorted(append(slices.Clone(a), b...))
		want := float64(all[(len(all)-1)/2]+all[len(all)/2]) / 2
		equal(t, findMedianSortedArrays(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	equal(t, findMedianSortedArrays(rising(0, 1000), rising(1000, 1000)), 999.5)
	equal(t, findMedianSortedArrays(rising(1000, 1000), rising(0, 1000)), 999.5)
	equal(t, findMedianSortedArrays(nil, rising(0, 1000)), 499.5)
	equal(t, findMedianSortedArrays([]int{-1000000}, []int{-999999}), -999999.5)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
