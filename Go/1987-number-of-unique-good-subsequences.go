// Time: O(n)
// Space: O(1)
// Topic: String, Dynamic Programming, Counting

func numberOfUniqueGoodSubsequences(binary string) int {
	const mod = 1_000_000_007
	// Distinct subsequences that start with 1, split by their last digit.
	zeros, ones, single := 0, 0, 0
	for _, digit := range binary {
		if digit == '0' {
			zeros = (zeros + ones) % mod
			single = 1
		} else {
			ones = (zeros + ones + 1) % mod
		}
	}
	return (zeros + ones + single) % mod
}
