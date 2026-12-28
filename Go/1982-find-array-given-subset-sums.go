// Time: O(2^n + n * r), r = max(sums) - min(sums)
// Space: O(n * r)
// Topic: Array, Counting, Dynamic Programming

import "slices"

func recoverArray(n int, sums []int) []int {
	lowest := slices.Min(sums)
	size := slices.Max(sums) - lowest + 1
	// Relative to the lowest sum these are the subset sums of the absolute values.
	missing := make([]int, size)
	for _, sum := range sums {
		missing[sum-lowest]++
	}
	known := make([]int, size)
	known[0] = 1
	missing[0]--
	result := make([]int, n)
	reach := make([][]bool, n+1)
	reach[0] = make([]bool, size)
	reach[0][0] = true
	next := 0
	for i := range result {
		// The smallest unexplained sum is the next absolute value.
		for missing[next] == 0 {
			next++
		}
		result[i] = next
		reach[i+1] = slices.Clone(reach[i])
		for sum := size - 1 - next; sum >= 0; sum-- {
			if count := known[sum]; count > 0 {
				known[sum+next] += count
				missing[sum+next] -= count
				reach[i+1][sum+next] = true
			}
		}
	}
	// The negative numbers add up to the lowest sum.
	left := -lowest
	for i := n - 1; i >= 0; i-- {
		if !reach[i][left] {
			left -= result[i]
			result[i] = -result[i]
		}
	}
	return result
}
