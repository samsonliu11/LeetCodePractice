// Time: O(log k)
// Space: O(1)
// Topic: Math, Divide and Conquer, Number Theory

func sumOfNumbers(l int, r int, k int) int {
	const mod = 1_000_000_007
	// All numbers of one length: how many there are, their sum and 10^length.
	type block struct{ count, sum, shift int }
	join := func(a, b block) block {
		return block{
			a.count * b.count % mod,
			(a.sum*b.shift%mod*b.count + b.sum*a.count) % mod,
			a.shift * b.shift % mod,
		}
	}
	result, part := block{1, 0, 1}, block{r - l + 1, (l + r) * (r - l + 1) / 2, 10}
	for ; k > 0; k >>= 1 {
		if k&1 == 1 {
			result = join(result, part)
		}
		part = join(part, part)
	}
	return result.sum
}
