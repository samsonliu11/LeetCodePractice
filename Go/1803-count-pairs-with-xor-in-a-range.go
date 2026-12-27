// Time: O(n + V), where V = 2^15 bounds the values
// Space: O(V)
// Topic: Bit Manipulation, Counting, Prefix Count

import "slices"

func countPairs(nums []int, low int, high int) int {
	const values = 1 << 15
	var initial [values]int
	for _, x := range nums {
		initial[x]++
	}
	// below counts ordered pairs, each element with itself included, whose XOR is under limit.
	below := func(limit int) int {
		counts, total := slices.Clone(initial[:]), 0
		for ; limit > 0; limit >>= 1 {
			// An odd limit admits the pairs that match it except in the current lowest bit.
			if limit&1 == 1 {
				for x, count := range counts {
					total += count * counts[x^(limit-1)]
				}
			}
			for x := range len(counts) / 2 {
				counts[x] = counts[2*x] + counts[2*x+1]
			}
			counts = counts[:len(counts)/2]
		}
		return total
	}
	return (below(high+1) - below(low)) / 2
}
