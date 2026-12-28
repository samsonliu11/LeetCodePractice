// Time: O(m^2 + m * b), m = digits of r in base b
// Space: O(m * b)
// Topic: String, Math, Digit Dynamic Programming, Combinatorics

import "math/big"

func countNumbers(l string, r string, b int) int {
	const mod = 1_000_000_007
	first, _ := new(big.Int).SetString(l, 10)
	last, _ := new(big.Int).SetString(r, 10)
	low, high := first.Text(b), last.Text(b)
	// ways[k][d] counts the non-decreasing strings of k digits that are at least d.
	ways := make([][11]int, len(high))
	for k := range ways {
		for d := b - 1; d >= 0; d-- {
			if k == 0 {
				ways[k][d] = 1
			} else {
				ways[k][d] = (ways[k][d+1] + ways[k-1][d]) % mod
			}
		}
	}
	// below counts the valid numbers less than limit and tells whether limit is valid.
	// Leading zeros never break the order, so shorter numbers need no extra care.
	below := func(limit string) (int, int) {
		total, previous := 0, 0
		for i := range len(limit) {
			digit := int(limit[i] - '0')
			for d := previous; d < digit; d++ {
				total += ways[len(limit)-1-i][d]
			}
			if digit < previous {
				return total, 0
			}
			previous = digit
		}
		return total, 1
	}
	start, _ := below(low)
	end, valid := below(high)
	return ((end+valid-start)%mod + mod) % mod
}
