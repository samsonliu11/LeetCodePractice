// Time: O((n + m) log m), m = edges.length
// Space: O(n + m)
// Topic: Graph, Shortest Path, Binary Search, Breadth-First Search

import (
	"slices"
	"sort"
)

func minimumThreshold(n int, edges [][]int, source int, target int, k int) int {
	type link struct{ to, weight int }
	neighbors := make([][]link, n)
	thresholds := []int{0}
	for _, edge := range edges {
		neighbors[edge[0]] = append(neighbors[edge[0]], link{edge[1], edge[2]})
		neighbors[edge[1]] = append(neighbors[edge[1]], link{edge[0], edge[2]})
		thresholds = append(thresholds, edge[2])
	}
	slices.Sort(thresholds)
	// valid searches layer by layer; layer h is reached with h heavy edges.
	valid := func(threshold int) bool {
		seen := make([]bool, n)
		layer := []int{source}
		for heavy := 0; heavy <= k && len(layer) > 0; heavy++ {
			var next []int
			for i := 0; i < len(layer); i++ {
				v := layer[i]
				if v == target {
					return true
				}
				if seen[v] {
					continue
				}
				seen[v] = true
				for _, edge := range neighbors[v] {
					if edge.weight > threshold {
						next = append(next, edge.to)
					} else if !seen[edge.to] {
						layer = append(layer, edge.to)
					}
				}
			}
			layer = next
		}
		return false
	}
	// Only the weights matter, and larger thresholds never hurt.
	at := sort.Search(len(thresholds), func(i int) bool { return valid(thresholds[i]) })
	if at == len(thresholds) {
		return -1
	}
	return thresholds[at]
}
