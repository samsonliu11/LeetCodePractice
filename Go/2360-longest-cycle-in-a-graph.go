// Time: O(n)
// Space: O(n)
// Topic: Graph, Cycle Detection

func longestCycle(edges []int) int {
	visited := make([]int, len(edges))
	clock, best := 0, -1
	for start := range edges {
		// Times at or after the start of this walk mark the nodes it has visited itself.
		began, v := clock+1, start
		for v >= 0 && visited[v] == 0 {
			clock++
			visited[v] = clock
			v = edges[v]
		}
		if v >= 0 && visited[v] >= began {
			best = max(best, clock-visited[v]+1)
		}
	}
	return best
}
