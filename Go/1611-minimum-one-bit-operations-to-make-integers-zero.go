// Time: O(log n)
// Space: O(1)
// Topic: Gray Code, Bit Manipulation

func minimumOneBitOperations(n int) int {
	// The operations walk along the reflected Gray code, so decode the position of n in it.
	steps := 0
	for ; n > 0; n >>= 1 {
		steps ^= n
	}
	return steps
}
