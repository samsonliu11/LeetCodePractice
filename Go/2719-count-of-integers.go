// Time: O(n^2 * d), n = num2.length, d = 10
// Space: O(n * d)
// Topic: String, Math, Combinatorics, Inclusion-Exclusion

func count(num1 string, num2 string, min_sum int, max_sum int) int {
	const mod = 1_000_000_007
	const size = 480 // more than max_sum + num2.length
	var factorial, inverse [size]int
	factorial[0], inverse[0], inverse[1] = 1, 1, 1
	for i := 1; i < size; i++ {
		factorial[i] = factorial[i-1] * i % mod
		if i > 1 {
			inverse[i] = (mod - mod/i) * inverse[mod%i] % mod
		}
	}
	for i := 1; i < size; i++ {
		inverse[i] = inverse[i] * inverse[i-1] % mod
	}
	choose := func(n, k int) int { return factorial[n] * inverse[k] % mod * inverse[n-k] % mod }
	// atMost counts the strings of r digits with a digit sum of at most sum: force some digits to
	// ten or more and correct by inclusion-exclusion.
	atMost := func(r, sum int) int {
		total := 0
		for forced := 0; forced <= r && 10*forced <= sum; forced++ {
			term := choose(r, forced) * choose(sum-10*forced+r, r) % mod
			if forced%2 == 1 {
				term = mod - term
			}
			total += term
		}
		return total % mod
	}
	// below counts the good integers less than limit and tells whether limit is good itself.
	below := func(limit string) (int, int) {
		total, sum := 0, 0
		for i := range len(limit) {
			digit, left := int(limit[i]-'0'), len(limit)-1-i
			for d := range digit {
				total += atMost(left, max_sum-sum-d) - atMost(left, min_sum-1-sum-d)
			}
			sum += digit
		}
		if min_sum <= sum && sum <= max_sum {
			return total, 1
		}
		return total, 0
	}
	low, _ := below(num1)
	high, last := below(num2)
	return ((high+last-low)%mod + mod) % mod
}
