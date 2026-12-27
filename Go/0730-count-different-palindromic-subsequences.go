// Time: O(n^2)
// Space: O(n^2)
// Topic: Dynamic Programming, String

func countPalindromicSubsequences(s string) int {
	const mod = 1_000_000_007
	n := len(s)
	next, previous := make([]int, n), make([]int, n)
	last := [4]int{-1, -1, -1, -1}
	for i := range n {
		previous[i] = last[s[i]-'a']
		if previous[i] >= 0 {
			next[previous[i]] = i
		}
		last[s[i]-'a'] = i
	}
	// count[i][j] is the number of distinct palindromes in s[i:j].
	count := make([][]int, n+1)
	for i := range count {
		count[i] = make([]int, n+1)
	}
	for i := n - 1; i >= 0; i-- {
		count[i][i+1] = 1
		for j := i + 2; j <= n; j++ {
			inner := count[i+1][j-1]
			if s[i] != s[j-1] {
				count[i][j] = (count[i+1][j] + count[i][j-1] - inner + mod) % mod
				continue
			}
			// Wrapping every inner palindrome in the letter c repeats those already wrapped by an
			// inner pair of c; the words c and cc are new unless c occurs inside.
			low, high := next[i], previous[j-1]
			total := 2 * inner
			switch {
			case low > high:
				total += 2
			case low == high:
				total++
			default:
				total += mod - count[low+1][high]
			}
			count[i][j] = total % mod
		}
	}
	return count[0][n]
}
