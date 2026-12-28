// Time: O(mn)
// Space: O(n)
// Topic: String, Dynamic Programming

func numDistinct(s string, t string) int {
	// ways[j] counts the choices of t[:j] in the scanned part of s. Counts that matter for the
	// result fit; others may wrap around, which addition tolerates.
	ways := make([]int, len(t)+1)
	ways[0] = 1
	for i := range len(s) {
		for j := min(i+1, len(t)); j > 0; j-- {
			if s[i] == t[j-1] {
				ways[j] += ways[j-1]
			}
		}
	}
	return ways[len(t)]
}
