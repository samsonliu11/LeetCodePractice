// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func earliestFullBloom(plantTime []int, growTime []int) int {
	order := make([]int, len(plantTime))
	for i := range order {
		order[i] = i
	}
	// Exchange argument: the seed that grows longer goes first.
	slices.SortFunc(order, func(a, b int) int { return growTime[b] - growTime[a] })
	planted, bloom := 0, 0
	for _, i := range order {
		planted += plantTime[i]
		bloom = max(bloom, planted+growTime[i])
	}
	return bloom
}
