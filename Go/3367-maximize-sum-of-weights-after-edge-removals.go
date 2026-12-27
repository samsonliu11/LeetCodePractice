// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Dynamic Programming, Greedy, Sorting

import "slices"

func maximizeSumOfWeights(edges [][]int, k int) int64 {
	type arc struct{ to, weight int }
	n := len(edges) + 1
	adjacent := make([][]arc, n)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], arc{e[1], e[2]})
		adjacent[e[1]] = append(adjacent[e[1]], arc{e[0], e[2]})
	}
	// visit returns the best subtree sums with at most k and at most k-1 kept child edges.
	var visit func(v, from int) (int, int)
	visit = func(v, from int) (int, int) {
		sum := 0
		var gains []int
		for _, a := range adjacent[v] {
			if a.to == from {
				continue
			}
			free, tied := visit(a.to, v)
			sum += free
			if gain := tied + a.weight - free; gain > 0 {
				gains = append(gains, gain)
			}
		}
		if len(gains) >= k {
			slices.SortFunc(gains, func(a, b int) int { return b - a })
		}
		for _, gain := range gains[:min(k-1, len(gains))] {
			sum += gain
		}
		if len(gains) >= k {
			return sum + gains[k-1], sum
		}
		return sum, sum
	}
	best, _ := visit(0, -1)
	return int64(best)
}
