// Time: O(n^3 * v^2 / w), n = operands, v = 1000, w = 64
// Space: O(n^2 * v / w)
// Topic: String, Dynamic Programming, Bit Manipulation, Stack

import "math/bits"

func scoreOfStudents(s string, answers []int) int {
	// Results above the largest answer only matter when they are later multiplied by zero,
	// so all of them share the value big.
	const big, words = 1001, 16
	type set [words]uint64
	add := func(to *set, value int) { to[value/64] |= 1 << (value % 64) }
	each := func(from *set, visit func(int)) {
		for w, word := range from {
			for ; word != 0; word &= word - 1 {
				visit(64*w + bits.TrailingZeros64(word))
			}
		}
	}
	n := (len(s) + 1) / 2
	results := make([][]set, n)
	for i := n - 1; i >= 0; i-- {
		results[i] = make([]set, n)
		add(&results[i][i], int(s[2*i]-'0'))
		for j := i + 1; j < n; j++ {
			for k := i; k < j; k++ {
				var right []int
				each(&results[k+1][j], func(b int) { right = append(right, b) })
				each(&results[i][k], func(a int) {
					for _, b := range right {
						value := a + b
						if s[2*k+1] == '*' {
							value = a * b
						}
						add(&results[i][j], min(value, big))
					}
				})
			}
		}
	}

	correct, product := 0, 1
	for i := range n {
		product *= int(s[2*i] - '0')
		if i == n-1 || s[2*i+1] == '+' {
			correct += product
			product = 1
		}
	}
	total := 0
	for _, answer := range answers {
		if answer == correct {
			total += 5
		} else if results[0][n-1][answer/64]>>(answer%64)&1 == 1 {
			total += 2
		}
	}
	return total
}
