// Time: O(n * log k)
// Space: O(n)
// Topic: Dynamic Programming, String

func numberOfArrays(s string, k int) int {
	const mod = 1_000_000_007
	n := len(s)
	// ways[i] counts the arrays that print as s[i:].
	ways := make([]int, n+1)
	ways[n] = 1
	for i := n - 1; i >= 0; i-- {
		if s[i] == '0' {
			continue
		}
		// At most ten terms below mod are added, so one reduction suffices.
		total, value := 0, 0
		for j := i; j < n; j++ {
			value = value*10 + int(s[j]-'0')
			if value > k {
				break
			}
			total += ways[j+1]
		}
		ways[i] = total % mod
	}
	return ways[0]
}
