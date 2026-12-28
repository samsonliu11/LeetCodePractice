// Time: O(n + v log log v), v = max(nums)
// Space: O(n + v)
// Topic: Tree, Depth-First Search, Number Theory, Hash Table

import "slices"

func sumOfAncestors(n int, edges [][]int, nums []int) int64 {
	// Two numbers multiply to a square exactly when their square-free parts are equal.
	free := make([]int, slices.Max(nums)+1)
	for x := range free {
		free[x] = x
	}
	for d := 2; d*d < len(free); d++ {
		// Going up, multiples of d^2 lose this factor; composite d change nothing any more.
		square := d * d
		for x := square; x < len(free); x += square {
			for free[x]%square == 0 {
				free[x] /= square
			}
		}
	}
	neighbors := make([][]int, n)
	for _, edge := range edges {
		neighbors[edge[0]] = append(neighbors[edge[0]], edge[1])
		neighbors[edge[1]] = append(neighbors[edge[1]], edge[0])
	}
	total := 0
	onPath := make([]int, len(free))
	var visit func(v, parent int)
	visit = func(v, parent int) {
		part := free[nums[v]]
		total += onPath[part]
		onPath[part]++
		for _, next := range neighbors[v] {
			if next != parent {
				visit(next, v)
			}
		}
		onPath[part]--
	}
	visit(0, -1)
	return int64(total)
}
