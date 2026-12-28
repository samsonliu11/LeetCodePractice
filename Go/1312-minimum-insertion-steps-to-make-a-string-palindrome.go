// Time: O(n^2)
// Space: O(n)
// Topic: String, Dynamic Programming

func minInsertions(s string) int {
	n := len(s)
	// steps[j] is the answer for s[i:j+1]; row i only needs row i+1.
	steps := make([]int, n)
	for i := n - 2; i >= 0; i-- {
		diagonal := 0
		for j := i + 1; j < n; j++ {
			below := steps[j]
			if s[i] == s[j] {
				steps[j] = diagonal
			} else {
				steps[j] = min(below, steps[j-1]) + 1
			}
			diagonal = below
		}
		steps[i] = 0
	}
	return steps[n-1]
}
