// Time: O(log^2 n)
// Space: O(log n)
// Topic: Digit Dynamic Programming, Combinatorics

import "strconv"

func numDupDigitsAtMostN(n int) int {
	digits := strconv.Itoa(n + 1)
	// arrange counts ordered choices of k distinct digits out of the available ones.
	arrange := func(available, k int) int {
		ways := 1
		for i := range k {
			ways *= available - i
		}
		return ways
	}
	// Count numbers below n+1 without repetition: shorter ones first, then by common prefix.
	distinct := 0
	for size := 1; size < len(digits); size++ {
		distinct += 9 * arrange(9, size-1)
	}
	used := 0
	for i, c := range digits {
		digit := int(c - '0')
		for smaller := range digit {
			if used>>smaller&1 == 0 && (i > 0 || smaller > 0) {
				distinct += arrange(9-i, len(digits)-1-i)
			}
		}
		if used>>digit&1 == 1 {
			break
		}
		used |= 1 << digit
	}
	return n - distinct
}
