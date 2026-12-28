// Time: O(n^2)
// Space: O(n)
// Topic: String, Dynamic Programming, Two Pointers

func minCut(s string) int {
	n := len(s)
	// cuts[i] is the number of cuts for s[:i], counting one in front of the string as -1.
	cuts := make([]int, n+1)
	for i := range cuts {
		cuts[i] = i - 1
	}
	for center := range n {
		// Centers go left to right, so cuts[left] is final when it is used.
		for _, right := range [2]int{center, center + 1} {
			for left := center; left >= 0 && right < n && s[left] == s[right]; left-- {
				right++
				cuts[right] = min(cuts[right], cuts[left]+1)
			}
		}
	}
	return cuts[n]
}
