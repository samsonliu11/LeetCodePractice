// Time: O(gn), g = 20 groups
// Space: O(n)
// Topic: Tree, Depth-First Search, Counting

func interactionCosts(n int, edges [][]int, group []int) int64 {
	// Linked lists of edge ends; end 2i belongs to edges[i][0].
	first, next := make([]int32, n), make([]int32, 2*len(edges))
	for v := range first {
		first[v] = -1
	}
	for i, edge := range edges {
		for side, v := range edge {
			next[2*i+side], first[v] = first[v], int32(2*i+side)
		}
	}
	parent, order := make([]int, n), make([]int, 1, n)
	parent[0] = -1
	for i := 0; i < len(order); i++ {
		v := order[i]
		for end := first[v]; end >= 0; end = next[end] {
			if to := edges[end/2][1-end%2]; to != parent[v] {
				parent[to] = v
				order = append(order, to)
			}
		}
	}
	// Number the nodes by their place in the order, so that every pass reads memory in sequence.
	place := make([]int, n)
	for i, v := range order {
		place[v] = i
	}
	up, label := make([]int32, n), make([]int8, n)
	var size [21]int
	for i, v := range order {
		label[i] = int8(group[v])
		size[group[v]]++
		if i > 0 {
			up[i] = int32(place[parent[v]])
		}
	}
	total := 0
	below := make([]int32, n)
	for g, members := range size {
		if members < 2 {
			continue
		}
		// An edge is used by every pair with one member below it and one elsewhere.
		clear(below)
		for i := n - 1; i > 0; i-- {
			count := below[i]
			if int(label[i]) == g {
				count++
			}
			total += int(count) * (members - int(count))
			below[up[i]] += count
		}
	}
	return int64(total)
}
