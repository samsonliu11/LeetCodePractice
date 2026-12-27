// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, String

func numberOfCombinations(num string) int {
	const mod = 1_000_000_007
	n := len(num)
	// Lengths are added in ascending order: ways[i] counts the splits of num[:i] whose last
	// number has at most the current length, and exact[i] those with exactly this length.
	ways, exact := make([]int, n+1), make([]int, n+1)
	ways[0] = 1
	common := make([]int, n+1)
	for size := 1; size <= n; size++ {
		// common[i] is the longest common prefix of the suffixes at i and i+size.
		common[n-size] = 0
		for i := n - size - 1; i >= 0; i-- {
			if num[i] == num[i+size] {
				common[i] = common[i+1] + 1
			} else {
				common[i] = 0
			}
		}
		clear(exact[:size])
		for end := size; end <= n; end++ {
			start := end - size
			exact[end] = 0
			if num[start] == '0' {
				continue
			}
			total := ways[start]
			if before := start - size; before >= 0 {
				// The previous number may have equal length only if it is not larger.
				if same := common[before]; same < size && num[before+same] > num[start+same] {
					total += mod - exact[start]
				}
			}
			exact[end] = total % mod
			ways[end] = (ways[end] + exact[end]) % mod
		}
	}
	return ways[n]
}
