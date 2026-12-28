// Time: O(n^2), n = s.length
// Space: O(n)
// Topic: String, Dynamic Programming, Combinatorics

import "math/bits"

func countKReducibleNumbers(s string, k int) int {
	const mod = 1_000_000_007
	// smaller[c] counts the prefixes below that of s with c set bits.
	smaller := make([]int, len(s)+1)
	ones := 0
	for i := range len(s) {
		for c := i + 1; c > 0; c-- {
			smaller[c] = (smaller[c] + smaller[c-1]) % mod
		}
		if s[i] == '1' {
			// The prefix of s itself, followed by a zero.
			smaller[ones]++
			ones++
		}
	}
	// steps[c] is the number of operations from c to 1.
	steps := make([]int, len(s)+1)
	total := 0
	for c := 1; c <= len(s); c++ {
		if c > 1 {
			steps[c] = steps[bits.OnesCount(uint(c))] + 1
		}
		if steps[c] < k {
			total += smaller[c]
		}
	}
	return total % mod
}
