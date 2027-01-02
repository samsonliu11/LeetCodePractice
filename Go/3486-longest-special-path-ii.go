// Time: O(n + V), where V is the largest value
// Space: O(n + V)
// Topic: Tree, Depth-First Search, Sliding Window, Prefix Sum

import "slices"

func longestSpecialPath(edges [][]int, nums []int) []int {
	type link struct{ to, length int }
	links := make([][]link, len(nums))
	for _, e := range edges {
		links[e[0]] = append(links[e[0]], link{e[1], e[2]})
		links[e[1]] = append(links[e[1]], link{e[0], e[2]})
	}
	// Path positions are 1-based: last[value] is its deepest one and reach their distances.
	last := make([]int, slices.Max(nums)+1)
	reach := make([]int, 1, len(nums)+1)
	longest, fewest := 0, 1
	// first >= second are the two deepest positions whose value occurs again further down.
	var visit func(v, parent, distance, first, second int)
	visit = func(v, parent, distance, first, second int) {
		position, previous := len(reach), last[nums[v]]
		reach = append(reach, distance)
		last[nums[v]] = position
		if previous > first {
			first, second = previous, first
		} else {
			second = max(second, previous)
		}
		// One repeated pair is allowed, so the path starts right below second.
		length, nodes := distance-reach[second+1], position-second
		if length > longest || length == longest && nodes < fewest {
			longest, fewest = length, nodes
		}
		for _, e := range links[v] {
			if e.to != parent {
				visit(e.to, v, distance+e.length, first, second)
			}
		}
		last[nums[v]] = previous
		reach = reach[:position]
	}
	visit(0, -1, 0, 0, 0)
	return []int{longest, fewest}
}
