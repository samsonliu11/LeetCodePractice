// Time: O(log n)
// Space: O(1)
// Topic: Bit Manipulation, Digit Dynamic Programming

import "math/bits"

func findIntegers(n int) int {
	// Fibonacci: count[b] numbers of b free bits have no two adjacent ones.
	var count [32]int
	count[0], count[1] = 1, 2
	for b := 2; b < len(count); b++ {
		count[b] = count[b-1] + count[b-2]
	}
	total := 0
	for b := bits.Len(uint(n)) - 1; b >= 0; b-- {
		if n>>b&1 == 0 {
			continue
		}
		// Numbers that agree with n above bit b and have a zero there.
		total += count[b]
		if n>>b&3 == 3 {
			return total
		}
	}
	return total + 1
}
