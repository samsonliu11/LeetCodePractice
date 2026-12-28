// Time: O(n log v), v = max(nums)
// Space: O(log v)
// Topic: Array, Bit Manipulation, Linear Basis

import "math/bits"

func maxXorSubsequences(nums []int) int {
	// Shared elements cancel out, so X XOR Y can be the XOR of any single subsequence.
	var basis [30]int // basis[b] has b as its highest bit
	for _, x := range nums {
		for x > 0 {
			top := bits.Len(uint(x)) - 1
			if basis[top] == 0 {
				basis[top] = x
				break
			}
			x ^= basis[top]
		}
	}
	best := 0
	for b := len(basis) - 1; b >= 0; b-- {
		best = max(best, best^basis[b])
	}
	return best
}
