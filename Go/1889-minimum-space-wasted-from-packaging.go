// Time: O(n + V + b log b), where V bounds the sizes and b counts all boxes
// Space: O(V + b)
// Topic: Prefix Sum, Sorting, Counting

import (
	"math"
	"slices"
)

func minWastedSpace(packages []int, boxes [][]int) int {
	const mod = 1_000_000_007
	largest, total := slices.Max(packages), 0
	// fitting[s] is the number of packages of size at most s.
	fitting := make([]int, largest+1)
	for _, p := range packages {
		fitting[p]++
		total += p
	}
	for s := 1; s <= largest; s++ {
		fitting[s] += fitting[s-1]
	}
	best := math.MaxInt
	for _, supplier := range boxes {
		if slices.Max(supplier) < largest {
			continue
		}
		sizes := slices.Clone(supplier)
		slices.Sort(sizes)
		used, packed := 0, 0
		for _, size := range sizes {
			count := fitting[min(size, largest)]
			used += size * (count - packed)
			packed = count
		}
		best = min(best, used)
	}
	if best == math.MaxInt {
		return -1
	}
	return (best - total) % mod
}
