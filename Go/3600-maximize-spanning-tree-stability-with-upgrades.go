// Time: O(n + e log e)
// Space: O(n + e)
// Topic: Union-Find, Minimum Spanning Tree, Greedy

import (
	"math"
	"slices"
)

func maxStability(n int, edges [][]int, k int) int {
	parent := make([]int, n)
	for v := range parent {
		parent[v] = v
	}
	find := func(v int) int {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	joined := 0
	join := func(e []int) bool {
		a, b := find(e[0]), find(e[1])
		if a == b {
			return false
		}
		parent[a] = b
		joined++
		return true
	}

	stability := math.MaxInt
	var optional [][]int
	for _, e := range edges {
		if e[3] == 0 {
			optional = append(optional, e)
		} else if join(e) {
			stability = min(stability, e[2])
		} else {
			return -1
		}
	}
	// A maximum spanning tree is best at every rank, so its k weakest free edges get the upgrades.
	slices.SortFunc(optional, func(a, b []int) int { return b[2] - a[2] })
	var chosen []int
	for _, e := range optional {
		if join(e) {
			chosen = append(chosen, e[2])
		}
	}
	if joined < n-1 {
		return -1
	}
	if count := len(chosen); count > 0 {
		if k > 0 {
			stability = min(stability, 2*chosen[count-1])
		}
		if k < count {
			stability = min(stability, chosen[count-1-k])
		}
	}
	return stability
}
