// Time: O((m + n)^2)
// Space: O(m + n)
// Topic: String, Dynamic Programming

func longestPalindrome(word1 string, word2 string) int {
	s := word1 + word2
	n, best := len(s), 0
	// longest[j] is the longest palindromic subsequence of s[i:j+1].
	longest := make([]int, n)
	for i := n - 1; i >= 0; i-- {
		diagonal := 0
		longest[i] = 1
		for j := i + 1; j < n; j++ {
			below := longest[j]
			if s[i] == s[j] {
				longest[j] = diagonal + 2
				// Only an outermost pair that spans both words uses each of them.
				if i < len(word1) && j >= len(word1) {
					best = max(best, longest[j])
				}
			} else {
				longest[j] = max(below, longest[j-1])
			}
			diagonal = below
		}
	}
	return best
}
