// Time: O(n)
// Space: O(n)
// Topic: Graph, Cycle Detection

func countVisitedNodes(edges []int) []int {
	n := len(edges)
	answer, depth := make([]int, n), make([]int, n)
	path := make([]int, 0, n)
	for start := range edges {
		path = path[:0]
		v := start
		for depth[v] == 0 {
			path = append(path, v)
			depth[v] = len(path)
			v = edges[v]
		}
		if answer[v] == 0 {
			// The walk closed a new cycle, which begins at v.
			first := depth[v] - 1
			for _, u := range path[first:] {
				answer[u] = len(path) - first
			}
			path = path[:first]
		}
		for i := len(path) - 1; i >= 0; i-- {
			answer[path[i]] = answer[edges[path[i]]] + 1
		}
	}
	return answer
}
