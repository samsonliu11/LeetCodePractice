// Time: O(n)
// Space: O(1)
// Topic: Array, Greedy

func minNumberOperations(target []int) int {
	operations, previous := 0, 0
	for _, height := range target {
		// Only a rise needs operations that start here.
		operations += max(height-previous, 0)
		previous = height
	}
	return operations
}
