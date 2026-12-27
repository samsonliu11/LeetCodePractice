// Time: O(n * 2^n)
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask, Topological Sort

import "math/bits"

func maxProfit(n int, edges [][]int, score []int) int {
	before := make([]int, n)
	for _, e := range edges {
		before[e[1]] |= 1 << e[0]
	}
	// best[mask] is the top profit of placing exactly mask first, or -1 if that breaks the order.
	// The total is at most 10^5 * 253, so int32 is enough.
	best := make([]int32, 1<<n)
	for mask := 1; mask < len(best); mask++ {
		best[mask] = -1
	}
	for mask, value := range best {
		if value < 0 {
			continue
		}
		position := bits.OnesCount(uint(mask)) + 1
		for free := len(best) - 1 ^ mask; free > 0; free &= free - 1 {
			v := bits.TrailingZeros(uint(free))
			if before[v]&^mask == 0 {
				next := mask | 1<<v
				best[next] = max(best[next], value+int32(score[v]*position))
			}
		}
	}
	return int(best[len(best)-1])
}
