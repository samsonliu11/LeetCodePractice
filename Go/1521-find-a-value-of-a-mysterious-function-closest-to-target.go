// Time: O(n log v), v = max(arr)
// Space: O(log v)
// Topic: Array, Bit Manipulation

import "math"

func closestToTarget(arr []int, target int) int {
	best := math.MaxInt
	// The ANDs of all subarrays that end here only lose bits, so few of them are distinct.
	var values []int
	for _, x := range arr {
		kept := 0
		for _, value := range values {
			value &= x
			if kept == 0 || values[kept-1] != value {
				values[kept] = value
				kept++
			}
		}
		values = values[:kept]
		if kept == 0 || values[kept-1] != x {
			values = append(values, x)
		}
		for _, value := range values {
			best = min(best, max(value-target, target-value))
		}
	}
	return best
}
