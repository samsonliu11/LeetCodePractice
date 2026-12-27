// Time: O(n + V * 2^p), where V = 30 bounds the values and p = 10 counts the primes below V
// Space: O(2^p)
// Topic: Bitmask, Dynamic Programming, Number Theory

func numberOfGoodSubsets(nums []int) int {
	const mod = 1_000_000_007
	var counts [31]int
	for _, x := range nums {
		counts[x]++
	}
	// ways[mask] counts selections of numbers above 1 whose product uses exactly these primes.
	var ways [1 << 10]int
	ways[0] = 1
	for x := 2; x <= 30; x++ {
		mask, rest := 0, x
		for i, prime := range []int{2, 3, 5, 7, 11, 13, 17, 19, 23, 29} {
			if rest%prime == 0 {
				rest /= prime
				mask |= 1 << i
			}
		}
		// A leftover factor means that x is divisible by a square.
		if rest > 1 {
			continue
		}
		for used := range ways {
			if used&mask == mask {
				ways[used] = (ways[used] + ways[used^mask]*counts[x]) % mod
			}
		}
	}
	total := 0
	for _, count := range ways[1:] {
		total += count
	}
	total %= mod
	for range counts[1] {
		total = total * 2 % mod
	}
	return total
}
