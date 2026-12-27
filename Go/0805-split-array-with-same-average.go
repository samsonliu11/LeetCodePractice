// Time: O(2^(n/2))
// Space: O(2^(n/2))
// Topic: Meet in the Middle, Bitmask, Hash Table

import (
	"math/bits"
	"slices"
)

func splitArraySameAverage(nums []int) bool {
	n, total := len(nums), 0
	for _, x := range nums {
		total += x
	}
	// After shifting by the average (scaled by n), a part has the common average iff it sums to 0.
	subsetSums := func(part []int) []int {
		sums := make([]int, 1<<len(part))
		for mask := 1; mask < len(sums); mask++ {
			sums[mask] = sums[mask&(mask-1)] + part[bits.TrailingZeros(uint(mask))]*n - total
		}
		return sums[1:]
	}
	if n == 1 {
		return false
	}
	left, right := subsetSums(nums[:n/2]), subsetSums(nums[n/2:])
	if slices.Contains(left, 0) || slices.Contains(right, 0) {
		return true
	}
	// The whole left half is left out: it could only pair with the whole right half, because the
	// complement of any other match would be a zero sum inside the right half.
	seen := make(map[int]bool, len(left))
	for _, sum := range left[:len(left)-1] {
		seen[-sum] = true
	}
	return slices.ContainsFunc(right, func(sum int) bool { return seen[sum] })
}
