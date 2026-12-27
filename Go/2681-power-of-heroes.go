// Time: O(n log n)
// Space: O(n)
// Topic: Sorting, Math, Prefix Sum

import "slices"

func sumOfPower(nums []int) int {
	const mod = 1_000_000_007
	total, minima := 0, 0
	for _, x := range slices.Sorted(slices.Values(nums)) {
		// minima sums the minimum over all groups of smaller heroes that x can join as maximum.
		total = (total + x*x%mod*(minima+x)) % mod
		minima = (2*minima + x) % mod
	}
	return total
}
