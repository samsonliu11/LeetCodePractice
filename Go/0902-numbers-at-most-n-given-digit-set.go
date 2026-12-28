// Time: O(d * log n), d = digits.length
// Space: O(log n)
// Topic: Array, Math, Digit Dynamic Programming

import "strconv"

func atMostNGivenDigitSet(digits []string, n int) int {
	limit := strconv.Itoa(n)
	total, power := 0, 1
	// matching counts numbers of the same length as the suffix that are not above it.
	matching := 1
	for i := len(limit) - 1; i >= 0; i-- {
		smaller, equal := 0, 0
		for _, digit := range digits {
			if digit[0] < limit[i] {
				smaller++
			} else if digit[0] == limit[i] {
				equal = matching
			}
		}
		matching = smaller*power + equal
		power *= len(digits)
		// All numbers with fewer digits than n count.
		if i > 0 {
			total += power
		}
	}
	return total + matching
}
