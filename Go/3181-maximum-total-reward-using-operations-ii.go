// Time: O(n log n + d * V / w), where d is the number of distinct values and w = 64
// Space: O(n + V / w)
// Topic: Dynamic Programming, Bitset, Knapsack

import "slices"

func maxTotalReward(rewardValues []int) int {
	values := slices.Compact(slices.Sorted(slices.Values(rewardValues)))
	// Taking the largest value last is optimal, so find the largest smaller total before it.
	largest := values[len(values)-1]
	reachable := make([]uint64, largest/64+1)
	reachable[0] = 1
	for _, value := range values[:len(values)-1] {
		// Totals below value move up by value. Sources and targets do not overlap.
		words, shift := value/64, value%64
		for i := 0; i*64 < value && i+words < len(reachable); i++ {
			block := reachable[i]
			if i == words {
				block &= 1<<shift - 1
			}
			reachable[i+words] |= block << shift
			if i+words+1 < len(reachable) {
				reachable[i+words+1] |= block >> (64 - shift)
			}
		}
	}
	total := largest - 1
	for reachable[total/64]>>(total%64)&1 == 0 {
		total--
	}
	return largest + total
}
