// Time: O(n * 3^t), t = target.length
// Space: O(2^t)
// Topic: Array, Dynamic Programming, Bitmask, Number Theory

import (
	"math"
	"math/bits"
)

func minimumIncrements(nums []int, target []int) int {
	full := 1<<len(target) - 1
	// multiple[set] is the least common multiple of the targets in set, at most 10^16.
	multiple := make([]int, full+1)
	multiple[0] = 1
	for set := 1; set <= full; set++ {
		low := bits.TrailingZeros(uint(set))
		a, b := multiple[set&(set-1)], target[low]
		x, y := a, b
		for y > 0 {
			x, y = y, x%y
		}
		multiple[set] = a / x * b
	}
	best := make([]int, full+1)
	for set := 1; set <= full; set++ {
		best[set] = math.MaxInt / 2
	}
	price := make([]int, full+1)
	for _, x := range nums {
		for set := 1; set <= full; set++ {
			price[set] = (multiple[set] - x%multiple[set]) % multiple[set]
		}
		// Going down leaves smaller sets without this number.
		for set := full; set > 0; set-- {
			for part := set; part > 0; part = (part - 1) & set {
				best[set] = min(best[set], best[set^part]+price[part])
			}
		}
	}
	return best[full]
}
