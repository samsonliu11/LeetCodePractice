// Time: O(log^2 n)
// Space: O(1)
// Topic: Trie, Counting

func findKthNumber(n int, k int) int {
	prefix := 1
	for k--; k > 0; {
		// Count the numbers up to n that start with this prefix.
		size := 0
		for low, high := prefix, prefix+1; low <= n; low, high = low*10, high*10 {
			size += min(high, n+1) - low
		}
		if size <= k {
			k -= size
			prefix++
		} else {
			k--
			prefix *= 10
		}
	}
	return prefix
}
