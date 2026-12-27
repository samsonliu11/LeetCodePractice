// Time: O(n)
// Space: O(n)
// Topic: Tree, Depth-First Search, Sorting

import "slices"

func placedCoins(edges [][]int, cost []int) []int64 {
	adjacent := make([][]int, len(cost))
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	coins := make([]int64, len(cost))
	// The best product uses the three largest costs, or the largest and the two smallest,
	// so each subtree reports at most five sorted values.
	var visit func(v, from int) []int
	visit = func(v, from int) []int {
		kept := []int{cost[v]}
		for _, u := range adjacent[v] {
			if u == from {
				continue
			}
			kept = append(kept, visit(u, v)...)
			slices.Sort(kept)
			if extra := len(kept) - 5; extra > 0 {
				kept = slices.Delete(kept, 2, 2+extra)
			}
		}
		last := len(kept) - 1
		if last < 2 {
			coins[v] = 1
		} else {
			top := kept[last]
			coins[v] = int64(max(0, top*kept[last-1]*kept[last-2], top*kept[0]*kept[1]))
		}
		return kept
	}
	visit(0, -1)
	return coins
}
