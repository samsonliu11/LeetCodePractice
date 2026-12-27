// Time: O(3^n)
// Space: O(2^n)
// Topic: Bitmask, Dynamic Programming

import (
	"math"
	"math/bits"
)

func minimumIncompatibility(nums []int, k int) int {
	n := len(nums)
	size := n / k
	// spread[mask] is the incompatibility of a valid subset, or -1.
	spread := make([]int, 1<<n)
	for mask := range spread {
		spread[mask] = -1
		if bits.OnesCount(uint(mask)) != size {
			continue
		}
		used, valid := 0, true
		for i, x := range nums {
			if mask>>i&1 == 1 {
				valid = valid && used>>x&1 == 0
				used |= 1 << x
			}
		}
		if valid {
			spread[mask] = bits.Len(uint(used)) - 1 - bits.TrailingZeros(uint(used))
		}
	}
	least := make([]int, 1<<n)
	for mask := 1; mask < len(least); mask++ {
		least[mask] = math.MaxInt
	}
	full := 1<<n - 1
	for mask, sum := range least {
		if sum == math.MaxInt || mask == full {
			continue
		}
		// Fixing the first unassigned element avoids counting the same partition repeatedly.
		first := (mask + 1) &^ mask
		others := full &^ mask &^ first
		for rest := others; ; rest = (rest - 1) & others {
			if s := spread[rest|first]; s >= 0 {
				next := mask | rest | first
				least[next] = min(least[next], sum+s)
			}
			if rest == 0 {
				break
			}
		}
	}
	if least[full] == math.MaxInt {
		return -1
	}
	return least[full]
}
