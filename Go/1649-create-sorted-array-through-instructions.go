// Time: O(n log V), where V is the largest value
// Space: O(V)
// Topic: Binary Indexed Tree, Array

import "slices"

func createSortedArray(instructions []int) int {
	const mod = 1_000_000_007
	tree := make([]int, slices.Max(instructions)+1)
	atMost := func(x int) int {
		count := 0
		for ; x > 0; x &= x - 1 {
			count += tree[x]
		}
		return count
	}
	cost := 0
	for i, x := range instructions {
		cost += min(atMost(x-1), i-atMost(x))
		for j := x; j < len(tree); j += j & -j {
			tree[j]++
		}
	}
	return cost % mod
}
