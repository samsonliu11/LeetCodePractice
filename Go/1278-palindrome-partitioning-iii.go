// Time: O(n^2 * k)
// Space: O(n^2)
// Topic: String, Dynamic Programming

import "slices"

func palindromePartition(s string, k int) int {
	n := len(s)
	// changes[i][j] turns s[i:j] into a palindrome.
	changes := make([][]int, n+1)
	for i := n; i >= 0; i-- {
		changes[i] = make([]int, n+1)
		for j := i + 2; j <= n; j++ {
			changes[i][j] = changes[i+1][j-1]
			if s[i] != s[j-1] {
				changes[i][j]++
			}
		}
	}
	// best[j] covers s[:j] with the current number of parts.
	best := slices.Clone(changes[0])
	for part := 2; part <= k; part++ {
		for j := n; j >= part; j-- {
			best[j] = n
			for i := part - 1; i < j; i++ {
				best[j] = min(best[j], best[i]+changes[i][j])
			}
		}
	}
	return best[n]
}
