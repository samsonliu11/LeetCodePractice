// Time: O(2^n * n)
// Space: O(n)
// Topic: Bitmask, Enumeration

import "math/bits"

func maximumGood(statements [][]int) int {
	n := len(statements)
	praised, accused := make([]int, n), make([]int, n)
	for i, row := range statements {
		for j, statement := range row {
			switch statement {
			case 0:
				accused[i] |= 1 << j
			case 1:
				praised[i] |= 1 << j
			}
		}
	}
	best := 0
	for good := range 1 << n {
		consistent := true
		for i := range n {
			if good>>i&1 == 1 && (praised[i]&^good != 0 || accused[i]&good != 0) {
				consistent = false
				break
			}
		}
		if consistent {
			best = max(best, bits.OnesCount(uint(good)))
		}
	}
	return best
}
