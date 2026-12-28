// Time: O(log n), n = primeFactors
// Space: O(1)
// Topic: Math, Recursion, Number Theory

func maxNiceDivisors(primeFactors int) int {
	const mod = 1_000_000_007
	// Exponents multiply under a fixed sum, so they are threes apart from one 4 or 2.
	if primeFactors <= 3 {
		return primeFactors
	}
	result, threes := 1, primeFactors/3
	switch primeFactors % 3 {
	case 1:
		result = 4
		threes--
	case 2:
		result = 2
	}
	for square := 3; threes > 0; threes >>= 1 {
		if threes&1 == 1 {
			result = result * square % mod
		}
		square = square * square % mod
	}
	return result
}
