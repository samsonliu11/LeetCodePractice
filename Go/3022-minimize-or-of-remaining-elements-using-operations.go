// Time: O(n log v), v = max(nums)
// Space: O(1)
// Topic: Array, Greedy, Bit Manipulation

func minOrAfterOperations(nums []int, k int) int {
	answer, cleared := 0, 0
	for b := 29; b >= 0; b-- {
		// Try to clear this bit together with all higher bits cleared so far.
		mask := cleared | 1<<b
		operations, value := 0, mask
		for _, x := range nums {
			// Close a group as soon as its AND is free of the mask; other elements are merged away.
			if value &= x; value == 0 {
				value = mask
			} else {
				operations++
			}
		}
		if operations <= k {
			cleared = mask
		} else {
			answer |= 1 << b
		}
	}
	return answer
}
