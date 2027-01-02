// Time: O(n) expected
// Space: O(n)
// Topic: Dynamic Programming, Prefix Sum, Hash Table

import "slices"

func maxSubarraySum(nums []int) int64 {
	// Without a non-negative element, one element alone is best. Otherwise empty sums are harmless.
	if best := slices.Max(nums); best < 0 {
		return int64(best)
	}
	// A subarray ending here sums to prefix minus the prefix before it, lowered by every removed
	// occurrence of x inside it. removed[x] is the least such value for x as of its last occurrence.
	removed := map[int]int{}
	best, prefix, lowest, least := 0, 0, 0, 0
	for _, x := range nums {
		if x < 0 {
			// Starts before an older occurrence are also in lowest, only with a weaker value.
			removed[x] = min(removed[x], lowest) + x
			least = min(least, removed[x])
		}
		prefix += x
		best = max(best, prefix-least)
		lowest = min(lowest, prefix)
		least = min(least, prefix)
	}
	return int64(best)
}
