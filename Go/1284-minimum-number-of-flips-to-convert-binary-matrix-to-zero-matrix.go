// Time: O(2^(mn) * mn)
// Space: O(mn)
// Topic: Bitmask, Enumeration, Matrix

import "math/bits"

func minFlips(mat [][]int) int {
	rows, cols := len(mat), len(mat[0])
	board := 0
	flips := make([]int, rows*cols)
	for r, row := range mat {
		for c, x := range row {
			board |= x << (r*cols + c)
			for i := range rows {
				for j := range cols {
					if max(r-i, i-r)+max(c-j, j-c) <= 1 {
						flips[r*cols+c] |= 1 << (i*cols + j)
					}
				}
			}
		}
	}
	// Order and repetition do not matter, so a solution is a set of cells.
	best := -1
	for chosen := range 1 << len(flips) {
		left := board
		for i, flip := range flips {
			if chosen>>i&1 == 1 {
				left ^= flip
			}
		}
		if steps := bits.OnesCount(uint(chosen)); left == 0 && (best < 0 || steps < best) {
			best = steps
		}
	}
	return best
}
