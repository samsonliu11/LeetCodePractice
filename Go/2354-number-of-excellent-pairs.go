// Time: O(n log n + b), b = 30 bits
// Space: O(n + b)
// Topic: Array, Bit Manipulation, Sorting, Counting

import (
	"math/bits"
	"slices"
)

func countExcellentPairs(nums []int, k int) int64 {
	distinct := slices.Clone(nums)
	slices.Sort(distinct)
	distinct = slices.Compact(distinct)
	// The bits of OR and AND together are the bits of both numbers.
	var having [64]int
	for _, x := range distinct {
		having[bits.OnesCount(uint(x))]++
	}
	pairs, partners := 0, 0
	// partners counts the numbers with at least k-a bits.
	for b := k; b < len(having); b++ {
		partners += having[b]
	}
	for a, count := range having {
		if a > 0 && k-a >= 0 {
			partners += having[k-a]
		}
		pairs += count * partners
	}
	return int64(pairs)
}
