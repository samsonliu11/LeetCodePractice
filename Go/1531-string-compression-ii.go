// Time: O(n^2 * k)
// Space: O(nk)
// Topic: Dynamic Programming, String

import "slices"

func getLengthOfOptimalCompression(s string, k int) int {
	n := len(s)
	// best[i][d] is the shortest encoding of s[:i] after exactly d deletions.
	best := make([][]int, n+1)
	for i := range best {
		best[i] = make([]int, k+1)
		for d := range best[i] {
			best[i][d] = n + 1
		}
	}
	best[0][0] = 0
	for i := 1; i <= n; i++ {
		for d := 0; d <= min(k, i); d++ {
			if d > 0 {
				best[i][d] = best[i-1][d-1]
			}
			// Keep s[i-1] as the end of a run that reaches back to j, deleting other letters.
			kept, dropped := 0, 0
			for j := i - 1; j >= 0; j-- {
				if s[j] != s[i-1] {
					if dropped++; dropped > d {
						break
					}
					continue
				}
				kept++
				width := 1
				switch {
				case kept >= 100:
					width = 4
				case kept >= 10:
					width = 3
				case kept >= 2:
					width = 2
				}
				best[i][d] = min(best[i][d], best[j][d-dropped]+width)
			}
		}
	}
	return slices.Min(best[n])
}
