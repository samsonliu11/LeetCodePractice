// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Greedy

func maxChunksToSorted(arr []int) int {
	// The stack holds the maximum of each chunk; a smaller number merges chunks with larger ones.
	var maxima []int
	for _, x := range arr {
		highest := x
		for len(maxima) > 0 && maxima[len(maxima)-1] > x {
			highest = max(highest, maxima[len(maxima)-1])
			maxima = maxima[:len(maxima)-1]
		}
		maxima = append(maxima, highest)
	}
	return len(maxima)
}
