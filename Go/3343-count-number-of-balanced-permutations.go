// Time: O(n^2 * s), n = num.length, s = digit sum
// Space: O(n * s)
// Topic: String, Combinatorics, Dynamic Programming

func countBalancedPermutations(num string) int {
	const mod = 1_000_000_007
	total := 0
	var counts [10]int
	for i := range len(num) {
		total += int(num[i] - '0')
		counts[num[i]-'0']++
	}
	if total%2 == 1 {
		return 0
	}
	half, odd := total/2, len(num)/2
	// chosen[c][s] counts the sets of c positions of num with digit sum s.
	chosen := make([][]int, odd+1)
	for c := range chosen {
		chosen[c] = make([]int, half+1)
	}
	chosen[0][0] = 1
	for i := range len(num) {
		digit := int(num[i] - '0')
		for c := min(i+1, odd); c > 0; c-- {
			from, to := chosen[c-1][:half+1-min(digit, half+1)], chosen[c]
			for s, ways := range from {
				if value := to[s+digit] + ways; value < mod {
					to[s+digit] = value
				} else {
					to[s+digit] = value - mod
				}
			}
		}
	}
	// Order the digits on both sides, then ignore the order of equal ones.
	result, divisor := chosen[odd][half], 1
	for i := 2; i <= len(num)-odd; i++ {
		result = result * i % mod
	}
	for i := 2; i <= odd; i++ {
		result = result * i % mod
	}
	for _, count := range counts {
		for i := 2; i <= count; i++ {
			divisor = divisor * i % mod
		}
	}
	for exponent := mod - 2; exponent > 0; exponent >>= 1 {
		if exponent&1 == 1 {
			result = result * divisor % mod
		}
		divisor = divisor * divisor % mod
	}
	return result
}
