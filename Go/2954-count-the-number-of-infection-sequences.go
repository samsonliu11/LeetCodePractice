// Time: O(n + log M), where M is the modulus
// Space: O(1)
// Topic: Combinatorics, Math

func numberOfSequence(n int, sick []int) int {
	const mod = 1_000_000_007
	// Gaps interleave freely (a multinomial). Inside an inner gap every step but the last
	// chooses one of two ends; the outer gaps have a single order.
	ways, denominator := 1, 1
	placed, previous := 0, -1
	for i := 0; i <= len(sick); i++ {
		next := n
		if i < len(sick) {
			next = sick[i]
		}
		for size := 1; size < next-previous; size++ {
			placed++
			ways = ways * placed % mod
			denominator = denominator * size % mod
			if size > 1 && i > 0 && i < len(sick) {
				ways = ways * 2 % mod
			}
		}
		previous = next
	}
	for power := mod - 2; power > 0; power >>= 1 {
		if power&1 == 1 {
			ways = ways * denominator % mod
		}
		denominator = denominator * denominator % mod
	}
	return ways
}
