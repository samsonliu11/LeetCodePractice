// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func putMarbles(weights []int, k int) int64 {
	// Each of the k-1 cuts adds the two weights next to it; the outer weights always count.
	cuts := make([]int, len(weights)-1)
	for i := range cuts {
		cuts[i] = weights[i] + weights[i+1]
	}
	slices.Sort(cuts)
	difference := 0
	for i := range k - 1 {
		difference += cuts[len(cuts)-1-i] - cuts[i]
	}
	return int64(difference)
}
