// Time: O(m * target * n)
// Space: O(target * n)
// Topic: Array, Dynamic Programming

import (
	"math"
	"slices"
)

func minCost(houses []int, cost [][]int, m int, n int, target int) int {
	const unreachable = math.MaxInt / 2
	// best[g*n+c] ends with color c in the g-th neighborhood.
	best, next := make([]int, (target+1)*n), make([]int, (target+1)*n)
	for i := range best {
		best[i], next[i] = unreachable, unreachable
	}
	for i, painted := range houses {
		for g := 0; g <= min(i+1, target); g++ {
			// The two cheapest colors of the previous neighborhood count serve every new color.
			first, second, cheapest := unreachable, unreachable, -1
			if i == 0 && g == 1 {
				first, second = 0, 0
			} else if g > 0 {
				for c, value := range best[(g-1)*n : g*n] {
					if value < first {
						first, second, cheapest = value, first, c
					} else {
						second = min(second, value)
					}
				}
			}
			for c := range n {
				at := g*n + c
				if painted > 0 && painted != c+1 {
					continue
				}
				value := first
				if c == cheapest {
					value = second
				}
				value = min(value, best[at])
				if painted == 0 {
					value += cost[i][c]
				}
				next[at] = value
			}
		}
		best, next = next, best
		for i := range next {
			next[i] = unreachable
		}
	}
	answer := slices.Min(best[target*n:])
	if answer >= unreachable {
		return -1
	}
	return answer
}
