// Time: O(n + V), where V is the largest value
// Space: O(n + V)
// Topic: Tree, Depth-First Search, Sliding Window

import "slices"

func longestSpecialPath(edges [][]int, nums []int) []int {
	type arc struct{ to, length int }
	adjacent := make([][]arc, len(nums))
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], arc{e[1], e[2]})
		adjacent[e[1]] = append(adjacent[e[1]], arc{e[0], e[2]})
	}
	// latest[x] is one plus the depth of the deepest node with value x on the current root path.
	latest := make([]int, slices.Max(nums)+1)
	var prefix []int
	longest, fewest := 0, 1
	var visit func(v, from, distance, top int)
	visit = func(v, from, distance, top int) {
		depth, previous := len(prefix), latest[nums[v]]
		prefix = append(prefix, distance)
		latest[nums[v]] = depth + 1
		top = max(top, previous)
		length, nodes := distance-prefix[top], depth-top+1
		if length > longest || length == longest && nodes < fewest {
			longest, fewest = length, nodes
		}
		for _, a := range adjacent[v] {
			if a.to != from {
				visit(a.to, v, distance+a.length, top)
			}
		}
		latest[nums[v]] = previous
		prefix = prefix[:depth]
	}
	visit(0, -1, 0, 0)
	return []int{longest, fewest}
}
