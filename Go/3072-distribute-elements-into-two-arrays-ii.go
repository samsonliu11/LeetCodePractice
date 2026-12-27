// Time: O(n log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Coordinate Compression, Simulation

import (
	"slices"
	"sort"
)

func resultArray(nums []int) []int {
	values := slices.Clone(nums)
	slices.Sort(values)
	values = slices.Compact(values)
	var parts [2][]int
	trees := [2][]int{make([]int, len(values)+1), make([]int, len(values)+1)}
	greater := func(side, rank int) int {
		count := len(parts[side])
		for i := rank; i > 0; i &= i - 1 {
			count -= trees[side][i]
		}
		return count
	}
	for i, x := range nums {
		rank := sort.SearchInts(values, x) + 1
		side := i
		if i > 1 {
			a, b := greater(0, rank), greater(1, rank)
			side = 0
			if a < b || a == b && len(parts[0]) > len(parts[1]) {
				side = 1
			}
		}
		parts[side] = append(parts[side], x)
		for j := rank; j <= len(values); j += j & -j {
			trees[side][j]++
		}
	}
	return append(parts[0], parts[1]...)
}
