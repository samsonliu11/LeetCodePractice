// Time: O(v^2 log n), v = r - l + 1
// Space: O(v)
// Topic: Math, Linear Recurrence, Dynamic Programming, Number Theory

import "math/bits"

func zigZagArrays(n int, l int, r int) int {
	const mod = 1_000_000_007
	size := r - l + 1
	// ends[x] counts arrays that end at x with a rise. Mirroring all values turns them into
	// those that end with a fall, so both directions share one table.
	ends := make([]int, size)
	for x := range ends {
		ends[x] = 1
	}
	terms := make([]int, 2*size+2)
	for i := range terms {
		for _, count := range ends {
			terms[i] += count
		}
		terms[i] %= mod
		next, sum := make([]int, size), 0
		for x := range next {
			next[x] = sum
			sum = (sum + ends[size-1-x]) % mod
		}
		ends = next
	}
	inverse := func(x int) int {
		result := 1
		for exponent := mod - 2; exponent > 0; exponent >>= 1 {
			if exponent&1 == 1 {
				result = result * x % mod
			}
			x = x * x % mod
		}
		return result
	}

	// Berlekamp-Massey: terms[i] = sum of rule[j] * terms[i-1-j]. The table has size entries,
	// so such a rule exists and twice as many terms determine it.
	var rule, older []int
	olderAt, olderError := 0, 0
	for i, term := range terms {
		guess := 0
		for j, factor := range rule {
			guess = (guess + factor*terms[i-1-j]) % mod
		}
		miss := (term - guess + mod) % mod
		if miss == 0 {
			continue
		}
		if len(rule) == 0 {
			rule = make([]int, i+1)
			olderAt, olderError = i, miss
			continue
		}
		// Correct this term with the shifted rule that failed before.
		factor := miss * inverse(olderError) % mod
		fixed := make([]int, i-olderAt, i-olderAt+len(older))
		fixed[i-olderAt-1] = factor
		for _, x := range older {
			fixed = append(fixed, (mod-x)*factor%mod)
		}
		for len(fixed) < len(rule) {
			fixed = append(fixed, 0)
		}
		for j, x := range rule {
			fixed[j] = (fixed[j] + x) % mod
		}
		if i-len(rule) >= olderAt-len(older) {
			older, olderAt, olderError = rule, i, miss
		}
		rule = fixed
	}

	// x^(n-1) modulo the characteristic polynomial combines the first terms into the wanted one.
	order := len(rule)
	power := make([]int, order)
	power[0] = 1
	product := make([]int, 2*order)
	for b := bits.Len(uint(n-1)) - 1; b >= 0; b-- {
		clear(product)
		shift := (n - 1) >> b & 1
		for i, x := range power {
			for j, y := range power {
				product[i+j+shift] = (product[i+j+shift] + x*y) % mod
			}
		}
		for i := 2*order - 1; i >= order; i-- {
			for j, factor := range rule {
				product[i-1-j] = (product[i-1-j] + product[i]*factor) % mod
			}
		}
		copy(power, product)
	}
	result := 0
	for i, x := range power {
		result = (result + x*terms[i]) % mod
	}
	return 2 * result % mod
}
