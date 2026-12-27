// Time: O(n * (n + e))
// Space: O(n + e)
// Topic: Graph, Breadth-First Search, Bipartite Graph

func magnificentSets(n int, edges [][]int) int {
	adjacent := make([][]int, n+1)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	level := make([]int, n+1)
	queue := make([]int, 0, n)
	// layers returns the BFS depth from source and the smallest vertex reached, or 0 for an odd cycle.
	layers := func(source int) (int, int) {
		clear(level)
		level[source] = 1
		queue = append(queue[:0], source)
		first := source
		for head := 0; head < len(queue); head++ {
			v := queue[head]
			first = min(first, v)
			for _, u := range adjacent[v] {
				if level[u] == 0 {
					level[u] = level[v] + 1
					queue = append(queue, u)
				} else if level[u] == level[v] {
					return 0, first
				}
			}
		}
		return level[queue[len(queue)-1]], first
	}
	deepest := make([]int, n+1)
	for v := 1; v <= n; v++ {
		depth, component := layers(v)
		if depth == 0 {
			return -1
		}
		deepest[component] = max(deepest[component], depth)
	}
	total := 0
	for _, depth := range deepest {
		total += depth
	}
	return total
}
