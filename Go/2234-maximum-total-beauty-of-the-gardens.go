// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Sorting, Prefix Sum, Binary Search

import (
	"slices"
	"sort"
)

func maximumBeauty(flowers []int, newFlowers int64, target int, full int, partial int) int64 {
	short := []int{}
	for _, f := range flowers {
		if f < target {
			short = append(short, f)
		}
	}
	slices.Sort(short)
	// lift[j] is the cost of raising the j+1 smallest gardens to the level of the last of them.
	prefix, lift := make([]int, len(short)+1), make([]int, len(short))
	for i, f := range short {
		prefix[i+1] = prefix[i] + f
		lift[i] = f*(i+1) - prefix[i+1]
	}
	best, budget := 0, int(newFlowers)
	// Complete the fullest gardens and spend the rest on the lowest of the first i.
	for i := len(short); budget >= 0; i-- {
		beauty := (len(flowers) - i) * full
		if i > 0 {
			raised := sort.SearchInts(lift[:i], budget+1)
			level := min(target-1, (budget+prefix[raised])/raised)
			beauty += level * partial
		}
		best = max(best, beauty)
		if i == 0 {
			break
		}
		budget -= target - short[i-1]
	}
	return int64(best)
}
