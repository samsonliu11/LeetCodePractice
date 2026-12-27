// Time: O(n * (n + e))
// Space: O(n + e)
// Topic: Graph, Breadth-First Search

func findShortestCycle(n int, edges [][]int) int {
	adjacent := make([][]int, n)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	best := n + 1
	depth, from := make([]int, n), make([]int, n)
	queue := make([]int, 0, n)
	for source := range n {
		clear(depth)
		depth[source], from[source] = 1, -1
		queue = append(queue[:0], source)
		// From a vertex on a shortest cycle, the closing edge gives its exact length.
		for head := 0; head < len(queue) && 2*depth[queue[head]]-1 < best; head++ {
			v := queue[head]
			for _, u := range adjacent[v] {
				if depth[u] == 0 {
					depth[u], from[u] = depth[v]+1, v
					queue = append(queue, u)
				} else if from[v] != u {
					best = min(best, depth[v]+depth[u]-1)
				}
			}
		}
	}
	if best > n {
		return -1
	}
	return best
}
