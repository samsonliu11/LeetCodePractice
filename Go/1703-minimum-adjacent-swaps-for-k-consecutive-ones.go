// Time: O(n)
// Space: O(n)
// Topic: Prefix Sum, Sliding Window, Median

import "math"

func minMoves(nums []int, k int) int {
	// Subtracting its rank turns the i-th one into the number of zeros before it. Gathering k
	// ones then means moving these values to a common one, best to their median.
	var zeros []int
	prefix := []int{0}
	for i, x := range nums {
		if x == 1 {
			shifted := i - len(zeros)
			zeros = append(zeros, shifted)
			prefix = append(prefix, prefix[len(prefix)-1]+shifted)
		}
	}
	best := math.MaxInt
	for start := 0; start+k <= len(zeros); start++ {
		middle := start + k/2
		lower := zeros[middle]*(k/2) - (prefix[middle] - prefix[start])
		upper := prefix[start+k] - prefix[middle] - zeros[middle]*(k-k/2)
		best = min(best, lower+upper)
	}
	return best
}
