// Time: O(n log n)
// Space: O(n)
// Topic: Sorting, Math, Combinatorics

import "slices"

func sumSubseqWidths(nums []int) int {
	const mod = 1_000_000_007
	order := slices.Sorted(slices.Values(nums))
	// The i-th smallest is the maximum of 2^i subsequences and, mirrored, the minimum.
	total, power := 0, 1
	for i, x := range order {
		total = (total + (x-order[len(order)-1-i]+mod)*power) % mod
		power = power * 2 % mod
	}
	return total
}
