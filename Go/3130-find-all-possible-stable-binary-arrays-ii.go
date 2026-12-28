// Time: O(s + s^2 / limit), s = zero + one
// Space: O(s)
// Topic: Combinatorics, Inclusion-Exclusion, Counting

func numberOfStableArrays(zero int, one int, limit int) int {
	const mod = 1_000_000_007
	size := max(zero, one) + 1
	factorial, inverse := make([]int, size+1), make([]int, size+1)
	factorial[0], inverse[0], inverse[1] = 1, 1, 1
	for i := 1; i <= size; i++ {
		factorial[i] = factorial[i-1] * i % mod
		if i > 1 {
			inverse[i] = (mod - mod/i) * inverse[mod%i] % mod
		}
	}
	for i := 1; i <= size; i++ {
		inverse[i] = inverse[i] * inverse[i-1] % mod
	}
	choose := func(n, k int) int {
		return factorial[n] * inverse[k] % mod * inverse[n-k] % mod
	}
	// split counts the ways to cut total equal digits into blocks of 1 to limit.
	split := func(total, blocks int) int {
		if blocks == 0 {
			return 0
		}
		ways := 0
		// Force some blocks above the limit and correct by inclusion-exclusion.
		for over := 0; over <= blocks && total-over*limit >= blocks; over++ {
			term := choose(blocks, over) * choose(total-over*limit-1, blocks-1) % mod
			if over%2 == 1 {
				term = mod - term
			}
			ways += term
		}
		return ways % mod
	}
	result := 0
	previous, current := 0, split(one, 1)
	for blocks := 1; blocks <= zero; blocks++ {
		following := split(one, blocks+1)
		// Blocks alternate: equally many in two ways, or one more on either side.
		result = (result + split(zero, blocks)*(previous+2*current+following)) % mod
		previous, current = current, following
	}
	return result
}
