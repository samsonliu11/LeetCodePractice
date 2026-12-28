// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func findMaximumElegance(items [][]int, k int) int64 {
	ordered := slices.Clone(items)
	slices.SortFunc(ordered, func(a, b []int) int { return b[0] - a[0] })
	seen := make([]bool, len(items)+1)
	// Later copies of a category in the top k can be traded for new categories, cheapest first.
	var spare []int
	profit, categories, best := 0, 0, 0
	for i, item := range ordered {
		fresh := !seen[item[1]]
		if i < k {
			profit += item[0]
			if !fresh {
				spare = append(spare, item[0])
			}
		} else {
			if len(spare) == 0 {
				break
			}
			if !fresh {
				continue
			}
			profit += item[0] - spare[len(spare)-1]
			spare = spare[:len(spare)-1]
		}
		if fresh {
			seen[item[1]] = true
			categories++
		}
		if i >= k-1 {
			best = max(best, profit+categories*categories)
		}
	}
	return int64(best)
}
