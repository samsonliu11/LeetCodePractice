// Time: O(n log n)
// Space: O(n + V), where V is the largest value
// Topic: Binary Indexed Tree, Array

import "slices"

func sumCounts(nums []int) int {
	const mod = 1_000_000_007
	n := len(nums)
	// The pair of trees supports range increments and prefix sums of the distinct counts
	// of all subarrays ending at the current index.
	slope, shift := make([]int, n+2), make([]int, n+2)
	add := func(from, x int) {
		for i := from; i <= n; i += i & -i {
			slope[i] += x
			shift[i] += x * (from - 1)
		}
	}
	prefix := func(end int) int {
		a, b := 0, 0
		for i := end; i > 0; i &= i - 1 {
			a += slope[i]
			b += shift[i]
		}
		return a*end - b
	}
	last := make([]int, slices.Max(nums)+1)
	squares, total := 0, 0
	for i, x := range nums {
		// Starts after the previous x gain one distinct value: (c+1)^2 = c^2 + 2c + 1.
		start, end := last[x]+1, i+1
		squares += 2*(prefix(end)-prefix(start-1)) + end - start + 1
		add(start, 1)
		add(end+1, -1)
		last[x] = end
		total = (total + squares) % mod
	}
	return total
}
