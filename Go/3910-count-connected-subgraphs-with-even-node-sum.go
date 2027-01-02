// Time: O(2^n * n + m)
// Space: O(n)
// Topic: Bit Manipulation, Graph, Enumeration

import "math/bits"

func evenSumSubgraphs(nums []int, edges [][]int) int {
	near := make([]uint, len(nums))
	for _, e := range edges {
		near[e[0]] |= 1 << e[1]
		near[e[1]] |= 1 << e[0]
	}
	odd := uint(0)
	for i, x := range nums {
		odd |= uint(x) << i
	}
	count := 0
	for set := uint(1); set < 1<<len(nums); set++ {
		if bits.OnesCount(set&odd)%2 == 1 {
			continue
		}
		// Flood the set from its lowest node, expanding every reached node once.
		reached := set & -set
		for pending := reached; pending != 0; {
			fresh := near[bits.TrailingZeros(pending)] & set &^ reached
			reached |= fresh
			pending = pending&(pending-1) | fresh
		}
		if reached == set {
			count++
		}
	}
	return count
}
