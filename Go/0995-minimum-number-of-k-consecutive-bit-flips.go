// Time: O(n)
// Space: O(n)
// Topic: Greedy, Sliding Window, Bit Manipulation

func minKBitFlips(nums []int, k int) int {
	// The leftmost 0 can only be fixed by a flip that starts there.
	starts := make([]int, len(nums))
	flips, parity := 0, 0
	for i, x := range nums {
		if i >= k {
			parity ^= starts[i-k]
		}
		if x^parity == 1 {
			continue
		}
		if i+k > len(nums) {
			return -1
		}
		starts[i] = 1
		parity ^= 1
		flips++
	}
	return flips
}
