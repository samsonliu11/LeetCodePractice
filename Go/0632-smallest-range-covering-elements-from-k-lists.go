// Time: O(n log n), where n counts all numbers
// Space: O(n)
// Topic: Sliding Window, Sorting, Hash Table

import "slices"

func smallestRange(nums [][]int) []int {
	type item struct{ value, list int }
	var items []item
	for i, list := range nums {
		for _, x := range list {
			items = append(items, item{x, i})
		}
	}
	slices.SortFunc(items, func(a, b item) int { return a.value - b.value })
	count := make([]int, len(nums))
	missing, left := len(nums), 0
	var best []int
	for _, right := range items {
		if count[right.list] == 0 {
			missing--
		}
		count[right.list]++
		for ; missing == 0; left++ {
			low := items[left]
			if best == nil || right.value-low.value < best[1]-best[0] {
				best = []int{low.value, right.value}
			}
			if count[low.list]--; count[low.list] == 0 {
				missing++
			}
		}
	}
	return best
}
