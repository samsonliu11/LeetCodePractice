// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, String

func distinctEchoSubstrings(text string) int {
	n := len(text)
	// common[j] is the longest common prefix of the suffixes at the current i and at j.
	common := make([]int, n+1)
	count := 0
	for i := n - 1; i >= 0; i-- {
		repeated := 0
		for j := i + 1; j < n; j++ {
			if text[i] == text[j] {
				common[j] = common[j+1] + 1
				repeated = max(repeated, common[j])
			} else {
				common[j] = 0
			}
		}
		// Count an echo only at its last occurrence, where no later suffix shares all of it.
		for half := repeated/2 + 1; i+2*half <= n; half++ {
			if common[i+half] >= half {
				count++
			}
		}
	}
	return count
}
