// Time: O(n + m)
// Space: O(1)
// Topic: Bit Manipulation, Math

func getXORSum(arr1 []int, arr2 []int) int {
	// AND distributes over XOR.
	left, right := 0, 0
	for _, x := range arr1 {
		left ^= x
	}
	for _, x := range arr2 {
		right ^= x
	}
	return left & right
}
