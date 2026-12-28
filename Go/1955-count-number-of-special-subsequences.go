// Time: O(n)
// Space: O(1)
// Topic: Array, Dynamic Programming, Counting

func countSpecialSubsequences(nums []int) int {
	const mod = 1_000_000_007
	// ending[d] counts the valid prefixes whose last digit is d.
	var ending [3]int
	for _, d := range nums {
		before := 1
		if d > 0 {
			before = ending[d-1]
		}
		ending[d] = (2*ending[d] + before) % mod
	}
	return ending[2]
}
