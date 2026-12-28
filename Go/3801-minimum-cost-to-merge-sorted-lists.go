// Time: O(3^n + 2^n * s + s log s), n = lists.length, s = total length
// Space: O(2^n + s)
// Topic: Array, Dynamic Programming, Bitmask, Sorting

import (
	"math"
	"math/bits"
	"slices"
)

func minMergeCost(lists [][]int) int64 {
	type item struct{ value, owner int }
	var items []item
	for i, list := range lists {
		for _, x := range list {
			items = append(items, item{x, i})
		}
	}
	slices.SortFunc(items, func(a, b item) int { return a.value - b.value })
	// Length and median of a merged list depend only on the set of its lists.
	size := make([]int, 1<<len(lists))
	median, cost := make([]int, len(size)), make([]int, len(size))
	for set := 1; set < len(size); set++ {
		low := bits.TrailingZeros(uint(set))
		rest := set & (set - 1)
		size[set] = size[rest] + len(lists[low])
		left := (size[set] + 1) / 2
		for _, x := range items {
			if left -= set >> x.owner & 1; left == 0 {
				median[set] = x.value
				break
			}
		}
		if rest == 0 {
			continue
		}
		// The last merge joins two parts; the first one keeps the lowest list.
		best := math.MaxInt
		for part := rest; part > 0; part = (part - 1) & rest {
			a, b := set^part, part
			gap := max(median[a]-median[b], median[b]-median[a])
			best = min(best, cost[a]+cost[b]+gap)
		}
		cost[set] = best + size[set]
	}
	return int64(cost[len(cost)-1])
}
