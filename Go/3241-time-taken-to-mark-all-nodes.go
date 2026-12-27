// Time: O(n)
// Space: O(n)
// Topic: Tree, Dynamic Programming, Rerooting

func timeTaken(edges [][]int) []int {
	n := len(edges) + 1
	adjacent := make([][]int, n)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	// Entering an odd node takes one unit of time and entering an even node takes two.
	enter := func(v int) int { return 2 - v%2 }
	parent := make([]int, n)
	parent[0] = -1
	order := make([]int, 0, n)
	order = append(order, 0)
	for i := 0; i < len(order); i++ {
		for _, u := range adjacent[order[i]] {
			if u != parent[order[i]] {
				parent[u] = order[i]
				order = append(order, u)
			}
		}
	}
	// first and second are the longest times into distinct branches at each node.
	first, second := make([]int, n), make([]int, n)
	offer := func(v, time int) {
		if time > first[v] {
			first[v], second[v] = time, first[v]
		} else if time > second[v] {
			second[v] = time
		}
	}
	for i := n - 1; i > 0; i-- {
		v := order[i]
		offer(parent[v], first[v]+enter(v))
	}
	for _, v := range order[1:] {
		p := parent[v]
		outside := first[p]
		if outside == first[v]+enter(v) {
			outside = second[p]
		}
		offer(v, outside+enter(p))
	}
	return first
}
