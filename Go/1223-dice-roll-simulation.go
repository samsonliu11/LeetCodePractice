// Time: O(n)
// Space: O(n)
// Topic: Array, Dynamic Programming, Counting

func dieSimulator(n int, rollMax []int) int {
	const mod = 1_000_000_007
	// ends[i][f] counts sequences of length i that end with face f.
	ends, total := make([][6]int, n+1), make([]int, n+1)
	total[0] = 1
	for i := 1; i <= n; i++ {
		for face, limit := range rollMax {
			count := total[i-1]
			// Remove those where this roll would be the first one beyond the limit.
			if start := i - 1 - limit; start >= 0 {
				count += mod - total[start] + ends[start][face]
			}
			ends[i][face] = count % mod
			total[i] += ends[i][face]
		}
		total[i] %= mod
	}
	return total[n]
}
