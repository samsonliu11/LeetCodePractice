// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, String

func deleteString(s string) int {
	n := len(s)
	// common[j] is the longest common prefix of the suffixes at the current i and at j.
	most, common := make([]int, n), make([]int, n+1)
	for i := n - 1; i >= 0; i-- {
		most[i] = 1
		for j := i + 1; j < n; j++ {
			if s[i] != s[j] {
				common[j] = 0
				continue
			}
			common[j] = common[j+1] + 1
			if common[j] >= j-i {
				most[i] = max(most[i], most[j]+1)
			}
		}
	}
	return most[0]
}
