// Time: O(n^3)
// Space: O(n^2)
// Topic: String, Dynamic Programming, Bitmask

func isScramble(s1 string, s2 string) bool {
	n := len(s1)
	// Bit j of match[size][i] tells whether s1[i:i+size] scrambles into s2[j:j+size].
	match := make([][]uint32, n+1)
	match[1] = make([]uint32, n)
	for i := range n {
		for j := range n {
			if s1[i] == s2[j] {
				match[1][i] |= 1 << j
			}
		}
	}
	for size := 2; size <= n; size++ {
		match[size] = make([]uint32, n-size+1)
		for i := range match[size] {
			var starts uint32
			for left := 1; left < size; left++ {
				right := size - left
				a, b := match[left][i], match[right][i+left]
				// Either both parts stay in order or the right one moves to the front.
				starts |= a&(b>>left) | b&(a>>right)
			}
			match[size][i] = starts
		}
	}
	return match[n][0]&1 == 1
}
