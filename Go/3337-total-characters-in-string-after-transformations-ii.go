// Time: O(n + c^3 log t), where c = 26 is the alphabet size
// Space: O(c^2)
// Topic: Matrix Exponentiation, Dynamic Programming, String

func lengthAfterTransformations(s string, t int, nums []int) int {
	const mod = 1_000_000_007
	type matrix [26][26]int
	var step matrix
	for from, reach := range nums {
		for d := 1; d <= reach; d++ {
			step[from][(from+d)%26] = 1
		}
	}
	// sizes[c] is the final length of a single letter c. Applying the powers to a vector avoids
	// half of the matrix products.
	var sizes [26]int
	for c := range sizes {
		sizes[c] = 1
	}
	for ; t > 0; t >>= 1 {
		if t&1 == 1 {
			var next [26]int
			for a, row := range step {
				for b, count := range row {
					next[a] = (next[a] + count*sizes[b]) % mod
				}
			}
			sizes = next
		}
		var square matrix
		for a := range step {
			for b, count := range step[a] {
				if count > 0 {
					for c, other := range step[b] {
						square[a][c] = (square[a][c] + count*other) % mod
					}
				}
			}
		}
		step = square
	}
	total := 0
	for _, c := range s {
		total += sizes[c-'a']
	}
	return total % mod
}
