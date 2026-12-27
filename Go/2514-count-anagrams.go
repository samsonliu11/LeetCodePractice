// Time: O(n + log M), where M is the modulus
// Space: O(n)
// Topic: Combinatorics, Number Theory, Counting

import "strings"

func countAnagrams(s string) int {
	const mod = 1_000_000_007
	// Build both sides of the product of multinomials and invert the denominator once.
	numerator, denominator := 1, 1
	for word := range strings.SplitSeq(s, " ") {
		var counts [26]int
		for i := range len(word) {
			counts[word[i]-'a']++
			numerator = numerator * (i + 1) % mod
			denominator = denominator * counts[word[i]-'a'] % mod
		}
	}
	for power := mod - 2; power > 0; power >>= 1 {
		if power&1 == 1 {
			numerator = numerator * denominator % mod
		}
		denominator = denominator * denominator % mod
	}
	return numerator
}
