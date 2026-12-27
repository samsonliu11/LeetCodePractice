// Time: O(k * sqrt(k))
// Space: O(k)
// Topic: Combinatorics, Generating Function, Dynamic Programming

func kInversePairs(n int, k int) int {
	const mod = 1_000_000_007
	// The answer is the coefficient of x^k in (1-x)(1-x^2)...(1-x^n) / (1-x)^n. Expanding the
	// product sums over sets of distinct parts up to n, signed by their number m = O(sqrt(k)).
	product, parts := make([]int, k+1), make([]int, k+1)
	product[0], parts[0] = 1, 1
	for m := 1; m <= n && m*(m+1)/2 <= k; m++ {
		// Raise all m parts by one, or first add a part 0; drop sets whose largest part is n+1.
		next := make([]int, k+1)
		for sum := m; sum <= k; sum++ {
			next[sum] = next[sum-m] + parts[sum-m]
			if sum > n {
				next[sum] += mod - parts[sum-n-1]
			}
			next[sum] %= mod
			if m%2 == 1 {
				product[sum] += mod - next[sum]
			} else {
				product[sum] += next[sum]
			}
		}
		parts = next
	}
	inverse := make([]int, k+2)
	inverse[1] = 1
	for i := 2; i <= k; i++ {
		inverse[i] = (mod - mod/i) * inverse[mod%i] % mod
	}
	// choose is C(n-1+i, i), the coefficient of x^i in 1 / (1-x)^n.
	total, choose := product[k]%mod, 1
	for i := 1; i <= k; i++ {
		choose = choose * (n - 1 + i) % mod * inverse[i] % mod
		total = (total + choose*(product[k-i]%mod)) % mod
	}
	return total
}
