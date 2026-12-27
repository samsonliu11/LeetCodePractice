// Time: O(mn)
// Space: O(n)
// Topic: Dynamic Programming, Bitset, Matrix

func hasValidPath(grid [][]byte) bool {
	rows, cols := len(grid), len(grid[0])
	if (rows+cols)%2 == 0 {
		return false
	}
	// Parity of the balance is fixed per cell, so bit b of a set stands for balance 2b or 2b+1.
	// Balances of 128 and more fall off the word, but too few steps remain to close them.
	balances := make([]uint64, cols)
	for r, row := range grid {
		for c, x := range row {
			set := balances[c]
			if c > 0 {
				set |= balances[c-1]
			}
			if r+c == 0 {
				set = 1
			}
			switch even := (r+c)%2 == 0; {
			case x == '(' && !even:
				set <<= 1
			case x == ')' && even:
				set >>= 1
			}
			balances[c] = set
		}
	}
	return balances[cols-1]&1 == 1
}
