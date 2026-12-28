// Time: O(n)
// Space: O(n)
// Topic: Tree, Dynamic Programming, Rerooting

func maxSubgraphScore(n int, edges [][]int, good []int) []int {
	neighbors := make([][]int, n)
	for _, edge := range edges {
		neighbors[edge[0]] = append(neighbors[edge[0]], edge[1])
		neighbors[edge[1]] = append(neighbors[edge[1]], edge[0])
	}
	parent, order := make([]int, n), make([]int, 1, n)
	for i := 0; i < len(order); i++ {
		for _, next := range neighbors[order[i]] {
			if next != parent[order[i]] || next == 0 && order[i] == 0 {
				parent[next] = order[i]
				order = append(order, next)
			}
		}
	}
	// First the best subgraph below every node, then the best one in all directions.
	score := make([]int, n)
	for i := n - 1; i >= 0; i-- {
		v := order[i]
		score[v] += 2*good[v] - 1
		if v != 0 {
			score[parent[v]] += max(0, score[v])
		}
	}
	for _, v := range order[1:] {
		rest := score[parent[v]] - max(0, score[v])
		score[v] += max(0, rest)
	}
	return score
}
