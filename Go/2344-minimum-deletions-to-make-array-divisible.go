// Time: O(n + m + log v), v = max(numsDivide)
// Space: O(1)
// Topic: Array, Number Theory

import "math"

func minOperations(nums []int, numsDivide []int) int {
	divisor := 0
	for _, x := range numsDivide {
		for x > 0 {
			divisor, x = x, divisor%x
		}
	}
	smallest := math.MaxInt
	for _, x := range nums {
		if x < smallest && divisor%x == 0 {
			smallest = x
		}
	}
	if smallest == math.MaxInt {
		return -1
	}
	// Everything below the smallest usable number has to go.
	deletions := 0
	for _, x := range nums {
		if x < smallest {
			deletions++
		}
	}
	return deletions
}
