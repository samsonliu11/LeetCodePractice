// Time: O(n)
// Space: O(1)
// Topic: Array, Counting

func threeEqualParts(arr []int) []int {
	n, ones := len(arr), 0
	for _, bit := range arr {
		ones += bit
	}
	if ones%3 != 0 {
		return []int{-1, -1}
	}
	if ones == 0 {
		return []int{0, n - 1}
	}
	// Each part owns a third of the ones; start holds where its value begins.
	var start [3]int
	seen := 0
	for i, bit := range arr {
		if bit == 1 {
			if seen%(ones/3) == 0 {
				start[seen/(ones/3)] = i
			}
			seen++
		}
	}
	// The last part has no freedom at its end, which fixes the length of the value.
	size := n - start[2]
	for i := range size {
		if arr[start[0]+i] != arr[start[2]+i] || arr[start[1]+i] != arr[start[2]+i] {
			return []int{-1, -1}
		}
	}
	return []int{start[0] + size - 1, start[1] + size}
}
