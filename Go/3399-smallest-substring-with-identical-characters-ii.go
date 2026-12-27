// Time: O(n log n)
// Space: O(n)
// Topic: Binary Search, String, Greedy

import "sort"

func minLength(s string, numOps int) int {
	n := len(s)
	// Length one requires a fully alternating string.
	mismatches := 0
	var runs []int
	for i := range n {
		mismatches += (int(s[i]) + i) % 2
		if i == 0 || s[i] != s[i-1] {
			runs = append(runs, 0)
		}
		runs[len(runs)-1]++
	}
	if min(mismatches, n-mismatches) <= numOps {
		return 1
	}
	// For a limit of at least two, a run needs one flip per limit+1 characters, and the flips
	// can always stay clear of the run borders.
	return 2 + sort.Search(n-1, func(i int) bool {
		flips := 0
		for _, run := range runs {
			flips += run / (i + 3)
		}
		return flips <= numOps
	})
}
