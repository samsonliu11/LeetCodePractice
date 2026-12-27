// Time: O(n + e)
// Space: O(n + e)
// Topic: Graph, Breadth-First Search

func secondMinimum(n int, edges [][]int, time int, change int) int {
	adjacent := make([][]int, n+1)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	distances := func(source int) []int {
		steps := make([]int, n+1)
		for v := range steps {
			steps[v] = -1
		}
		steps[source] = 0
		queue := []int{source}
		for head := 0; head < len(queue); head++ {
			v := queue[head]
			for _, u := range adjacent[v] {
				if steps[u] < 0 {
					steps[u] = steps[v] + 1
					queue = append(queue, u)
				}
			}
		}
		return steps
	}
	start, finish := distances(1), distances(n)
	shortest := start[n]
	// Backtracking over an edge always gives shortest+2; an edge inside a layer gives shortest+1.
	steps := shortest + 2
	for _, e := range edges {
		if start[e[0]]+finish[e[1]] == shortest || start[e[1]]+finish[e[0]] == shortest {
			steps = shortest + 1
			break
		}
	}
	now := 0
	for range steps {
		if now/change%2 == 1 {
			now += change - now%change
		}
		now += time
	}
	return now
}
