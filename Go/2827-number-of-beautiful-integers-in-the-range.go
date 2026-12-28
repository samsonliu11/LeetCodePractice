// Time: O(log^2 high * k * d), d = 10
// Space: O(k * log high)
// Topic: Math, Digit Dynamic Programming

import "strconv"

func numberOfBeautifulIntegers(low int, high int, k int) int {
	const center = 10
	// upTo counts the beautiful integers in [1, n].
	upTo := func(n int) int {
		limit := strconv.Itoa(n)
		// loose[b][m] counts smaller prefixes with balance b-center and remainder m.
		var loose [2*center + 1][20]int
		balance, remainder := center, 0
		for i := range len(limit) {
			var next [2*center + 1][20]int
			for b := 1; b < 2*center; b++ {
				for m, count := range loose[b][:k] {
					if count > 0 {
						for d := range 10 {
							next[b+1-2*(d%2)][(10*m+d)%k] += count
						}
					}
				}
			}
			digit := int(limit[i] - '0')
			for d := range digit {
				if i > 0 || d > 0 {
					next[balance+1-2*(d%2)][(10*remainder+d)%k]++
				}
			}
			// Shorter numbers start here.
			for d := 1; i > 0 && d <= 9; d++ {
				next[center+1-2*(d%2)][d%k]++
			}
			balance += 1 - 2*(digit%2)
			remainder = (10*remainder + digit) % k
			loose = next
		}
		if balance == center && remainder == 0 {
			return loose[center][0] + 1
		}
		return loose[center][0]
	}
	if low == 1 {
		return upTo(high)
	}
	return upTo(high) - upTo(low-1)
}
