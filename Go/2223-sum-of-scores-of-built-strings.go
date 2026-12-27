// Time: O(n)
// Space: O(n)
// Topic: Z-Function, String

func sumScores(s string) int64 {
	n := len(s)
	// match[i] is the longest common prefix of s and s[i:]; [left, right) is the last match window.
	match := make([]int, n)
	total := n
	for i, left, right := 1, 0, 0; i < n; i++ {
		if i < right {
			match[i] = min(match[i-left], right-i)
		}
		for i+match[i] < n && s[match[i]] == s[i+match[i]] {
			match[i]++
		}
		if i+match[i] > right {
			left, right = i, i+match[i]
		}
		total += match[i]
	}
	return int64(total)
}
