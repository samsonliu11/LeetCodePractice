// Time: O(2^n * n * r), r = rank of the remaining numbers
// Space: O(2^n)
// Topic: Array, Bit Manipulation, Linear Basis, Enumeration

import (
	"math/bits"
	"slices"
)

func maximizeXorAndXor(nums []int) int64 {
	n := len(nums)
	full := 1<<n - 1
	ands, xors, ors := make([]int32, full+1), make([]int32, full+1), make([]int32, full+1)
	for set := 1; set <= full; set++ {
		x, rest := int32(nums[bits.TrailingZeros(uint(set))]), set&(set-1)
		ands[set], xors[set], ors[set] = x, x^xors[rest], x|ors[rest]
		if rest > 0 {
			ands[set] &= ands[rest]
		}
	}
	best := 0
	for set := range ands {
		others := full ^ set
		// If A and C split the others, their XORs add up to total + 2 * (XOR(A) &^ total).
		total := xors[others]
		free := ors[others] &^ total
		fixed := int(ands[set]) + int(total)
		if fixed+2*int(free) <= best {
			continue
		}
		var basis [30]int32
		rank := 0
		for rest := others; rest > 0; rest &= rest - 1 {
			x := int32(nums[bits.TrailingZeros(uint(rest))]) & free
			for _, b := range basis[:rank] {
				x = min(x, x^b)
			}
			if x > 0 {
				basis[rank] = x
				rank++
			}
		}
		// Leading bits are distinct; sorting puts the highest one first.
		slices.SortFunc(basis[:rank], func(a, b int32) int { return int(b - a) })
		chosen := int32(0)
		for _, b := range basis[:rank] {
			chosen = max(chosen, chosen^b)
		}
		best = max(best, fixed+2*int(chosen))
	}
	return int64(best)
}
