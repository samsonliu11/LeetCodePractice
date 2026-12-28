// Time: O(n log n)
// Space: O(n)
// Topic: Array, Binary Search, Sorting, Dynamic Programming

import (
	"cmp"
	"slices"
)

func maxEnvelopes(envelopes [][]int) int {
	ordered := slices.Clone(envelopes)
	// Falling heights within one width keep equal widths from nesting.
	slices.SortFunc(ordered, func(a, b []int) int {
		return cmp.Or(a[0]-b[0], b[1]-a[1])
	})
	// tails[k] is the smallest height that ends a chain of k+1 envelopes.
	var tails []int
	for _, e := range ordered {
		at, _ := slices.BinarySearch(tails, e[1])
		if at == len(tails) {
			tails = append(tails, e[1])
		} else {
			tails[at] = e[1]
		}
	}
	return len(tails)
}
