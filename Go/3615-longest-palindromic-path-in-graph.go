// Time: O(2^n * n^2 * d^2), d = maximum degree
// Space: O(2^n * n)
// Topic: Graph, Dynamic Programming, Bitmask, String

import "math/bits"

func maxLen(n int, edges [][]int, label string) int {
	adjacent, same := make([]uint16, n), make([]uint16, n)
	for _, edge := range edges {
		adjacent[edge[0]] |= 1 << edge[1]
		adjacent[edge[1]] |= 1 << edge[0]
	}
	for i := range n {
		for j := range n {
			if label[i] == label[j] {
				same[i] |= 1 << j
			}
		}
	}
	// ends[used][u] is the set of v such that a palindrome from u to v visits exactly used.
	ends := make([][14]uint16, 1<<n)
	for u := range n {
		ends[1<<u][u] = 1 << u
		for rest := adjacent[u] & same[u]; rest > 0; rest &= rest - 1 {
			v := bits.TrailingZeros16(rest)
			ends[1<<u|1<<v][u] |= 1 << v
		}
	}
	best := 1
	for used := 1; used < 1<<n; used++ {
		for u := range n {
			for pairs := ends[used][u]; pairs > 0; pairs &= pairs - 1 {
				v := bits.TrailingZeros16(pairs)
				best = max(best, bits.OnesCount(uint(used)))
				// Extend both ends by equal letters.
				for left := adjacent[u] &^ uint16(used); left > 0; left &= left - 1 {
					a := bits.TrailingZeros16(left)
					for right := adjacent[v] & same[a] &^ uint16(used|1<<a); right > 0; right &= right - 1 {
						b := bits.TrailingZeros16(right)
						ends[used|1<<a|1<<b][a] |= 1 << b
					}
				}
			}
		}
	}
	return best
}
