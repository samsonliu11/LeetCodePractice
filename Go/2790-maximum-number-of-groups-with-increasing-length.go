// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func maxIncreasingGroups(usageLimits []int) int {
	ordered := slices.Clone(usageLimits)
	slices.Sort(ordered)
	// Spare uses of smaller limits fill the lower rows of the staircase 1, 2, 3, ...
	groups, available := 0, 0
	for _, limit := range ordered {
		available += limit
		if available >= (groups+1)*(groups+2)/2 {
			groups++
		}
	}
	return groups
}
