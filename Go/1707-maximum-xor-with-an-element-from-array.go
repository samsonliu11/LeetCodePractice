// Time: O((n + q * b) log n), where b = 30 is the number of bits
// Space: O(n)
// Topic: Binary Search, Bit Manipulation, Greedy

import (
	"slices"
	"sort"
)

func maximizeXor(nums []int, queries [][]int) []int {
	order := slices.Sorted(slices.Values(nums))
	answer := make([]int, len(queries))
	for i, query := range queries {
		x := query[0]
		left, right := 0, sort.SearchInts(order, query[1]+1)
		if right == 0 {
			answer[i] = -1
			continue
		}
		// The range holds the numbers sharing a bit prefix, so each bit splits it once.
		for bit := 1 << 29; bit > 0 && right-left > 1; bit >>= 1 {
			middle := left + sort.Search(right-left, func(j int) bool { return order[left+j]&bit > 0 })
			if middle < right && (x&bit == 0 || middle == left) {
				left = middle
			} else {
				right = middle
			}
		}
		answer[i] = x ^ order[left]
	}
	return answer
}
