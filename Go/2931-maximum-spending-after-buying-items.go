// Time: O(mn * log(mn))
// Space: O(mn)
// Topic: Greedy, Sorting, Matrix

import "slices"

func maxSpending(values [][]int) int64 {
	// Every shop offers its cheapest item first, so buying in global ascending order is possible.
	items := slices.Concat(values...)
	slices.Sort(items)
	total := 0
	for i, value := range items {
		total += (i + 1) * value
	}
	return int64(total)
}
