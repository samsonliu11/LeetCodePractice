// Time: O(p^3 log n), p = 22 pairs of neighboring rolls
// Space: O(p^2)
// Topic: Dynamic Programming, Matrix Exponentiation, Math

func distinctSequences(n int) int {
	const mod = 1_000_000_007
	const size = 22 // ordered pairs of different coprime rolls
	if n == 1 {
		return 6
	}
	type matrix [size][size]int
	var pairs [][2]int
	gcd := func(a, b int) int {
		for b > 0 {
			a, b = b, a%b
		}
		return a
	}
	for a := 1; a <= 6; a++ {
		for b := 1; b <= 6; b++ {
			if a != b && gcd(a, b) == 1 {
				pairs = append(pairs, [2]int{a, b})
			}
		}
	}
	// step[i][j] tells whether pair j may follow pair i, sharing its first roll.
	var step matrix
	for i, p := range pairs {
		for j, q := range pairs {
			if p[1] == q[0] && p[0] != q[1] {
				step[i][j] = 1
			}
		}
	}
	var vector [size]int
	for i := range vector {
		vector[i] = 1
	}
	for left := n - 2; left > 0; left >>= 1 {
		if left&1 == 1 {
			var next [size]int
			for i := range next {
				for j := range next {
					next[i] = (next[i] + step[i][j]*vector[j]) % mod
				}
			}
			vector = next
		}
		var square matrix
		for i := range size {
			for k := range size {
				if x := step[i][k]; x > 0 {
					for j := range size {
						square[i][j] = (square[i][j] + x*step[k][j]) % mod
					}
				}
			}
		}
		step = square
	}
	total := 0
	for _, x := range vector {
		total += x
	}
	return total % mod
}
