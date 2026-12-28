// Time: O(n log n)
// Space: O(n)
// Topic: Array, Greedy, Sorting

import "slices"

func minCost(basket1 []int, basket2 []int) int64 {
	a, b := slices.Clone(basket1), slices.Clone(basket2)
	slices.Sort(a)
	slices.Sort(b)
	cheapest := min(a[0], b[0])
	// Merge the sorted baskets; every second surplus copy has to change sides.
	var moved []int
	for i, j := 0, 0; i < len(a) || j < len(b); {
		if i < len(a) && j < len(b) && a[i] == b[j] {
			i++
			j++
			continue
		}
		surplus, at := a, &i
		if i == len(a) || j < len(b) && b[j] < a[i] {
			surplus, at = b, &j
		}
		if *at+1 == len(surplus) || surplus[*at] != surplus[*at+1] {
			return -1
		}
		moved = append(moved, surplus[*at])
		*at += 2
	}
	// moved is sorted: its cheaper half pays, or two swaps through the cheapest fruit do.
	total := 0
	for _, x := range moved[:len(moved)/2] {
		total += min(x, 2*cheapest)
	}
	return int64(total)
}
