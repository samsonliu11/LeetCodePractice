// Time: O(n log n + n * b + V), where values are below V = 2^b
// Space: O(n + V)
// Topic: Bit Manipulation, Greedy, Sorting

import (
	"math/bits"
	"slices"
)

func maximumStrongPairXor(nums []int) int {
	order := slices.Sorted(slices.Values(nums))
	// closest[p] is the largest value so far with bit prefix p; the smaller partner x of y must
	// satisfy 2x >= y, so only the largest candidate matters.
	width := bits.Len(uint(order[len(order)-1]))
	closest := make([]int32, 1<<width)
	best := 0
	for bit := width - 1; bit >= 0; bit-- {
		clear(closest[:1<<(width-bit)])
		wanted := best | 1
		for _, y := range order {
			prefix := y >> bit
			closest[prefix] = int32(y)
			if 2*int(closest[prefix^wanted]) >= y {
				best = wanted
				break
			}
		}
		best <<= 1
	}
	return best >> 1
}
