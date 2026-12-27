// Time: O(m * 3^n)
// Space: O(2^n)
// Topic: Bitmask, Dynamic Programming, Matrix

import (
	"math/bits"
	"slices"
)

func maxStudents(seats [][]byte) int {
	cols := len(seats[0])
	// most[mask] is the largest number of students so far with the last row seated as in mask.
	most := make([]int, 1<<cols)
	for _, row := range seats {
		usable := 0
		for c, seat := range row {
			if seat == '.' {
				usable |= 1 << c
			}
		}
		next := make([]int, 1<<cols)
		for mask := range next {
			if mask&^usable != 0 || mask&(mask<<1) != 0 {
				continue
			}
			// The row before may use any seat that is not diagonal to a chosen one.
			allowed := (1<<cols - 1) &^ (mask<<1 | mask>>1)
			best := most[0]
			for before := allowed; before > 0; before = (before - 1) & allowed {
				best = max(best, most[before])
			}
			next[mask] = best + bits.OnesCount(uint(mask))
		}
		most = next
	}
	return slices.Max(most)
}
