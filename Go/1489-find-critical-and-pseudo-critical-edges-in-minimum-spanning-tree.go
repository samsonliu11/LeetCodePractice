// Time: O(n + e log e)
// Space: O(n + e)
// Topic: Graph, Union-Find, Minimum Spanning Tree, Bridges

import "slices"

func findCriticalAndPseudoCriticalEdges(n int, edges [][]int) [][]int {
	order := make([]int, len(edges))
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return edges[a][2] - edges[b][2] })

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

	type arc struct{ to, id int }
	adjacent := make([][]arc, n)
	entry := make([]int, n)
	low := make([]int, n)
	clock := 0
	critical, pseudo := []int{}, []int{}
	var visit func(v, via int)
	visit = func(v, via int) {
		clock++
		entry[v], low[v] = clock, clock
		for _, a := range adjacent[v] {
			if a.id == via {
				continue
			}
			if entry[a.to] != 0 {
				low[v] = min(low[v], entry[a.to])
				// Each non-tree edge is seen from both ends; record it from the descendant.
				if entry[a.to] < entry[v] {
					pseudo = append(pseudo, a.id)
				}
				continue
			}
			visit(a.to, a.id)
			low[v] = min(low[v], low[a.to])
			if low[a.to] > entry[v] {
				critical = append(critical, a.id)
			} else {
				pseudo = append(pseudo, a.id)
			}
		}
	}

	// Contract all lighter edges; within one weight, bridges are critical and cycle edges optional.
	for start := 0; start < len(order); {
		end := start
		var touched []int
		for ; end < len(order) && edges[order[end]][2] == edges[order[start]][2]; end++ {
			id := order[end]
			a, b := find(edges[id][0]), find(edges[id][1])
			if a != b {
				adjacent[a] = append(adjacent[a], arc{b, id})
				adjacent[b] = append(adjacent[b], arc{a, id})
				touched = append(touched, a, b)
			}
		}
		for _, v := range touched {
			if entry[v] == 0 {
				visit(v, -1)
			}
		}
		for _, v := range touched {
			entry[v] = 0
			adjacent[v] = adjacent[v][:0]
		}
		for ; start < end; start++ {
			parent[find(edges[order[start]][0])] = find(edges[order[start]][1])
		}
	}
	return [][]int{critical, pseudo}
}
