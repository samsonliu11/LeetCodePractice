// Time: O(n)
// Space: O(n)
// Topic: Tree, Greedy, Breadth-First Search

func minimumFlips(n int, edges [][]int, start string, target string) []int {
	type link struct{ to, edge int }
	neighbors := make([][]link, n)
	for i, edge := range edges {
		neighbors[edge[0]] = append(neighbors[edge[0]], link{edge[1], i})
		neighbors[edge[1]] = append(neighbors[edge[1]], link{edge[0], i})
	}
	// up[v] leads to the parent of v.
	up, order := make([]link, n), make([]int, 1, n)
	up[0] = link{-1, -1}
	for i := 0; i < len(order); i++ {
		for _, next := range neighbors[order[i]] {
			if next.to != up[order[i]].to {
				up[next.to] = link{order[i], next.edge}
				order = append(order, next.to)
			}
		}
	}
	wrong := make([]bool, n)
	for v := range wrong {
		wrong[v] = start[v] != target[v]
	}
	// From the leaves on, only the edge to the parent can still correct a node.
	chosen := make([]bool, n-1)
	for i := n - 1; i > 0; i-- {
		if v := order[i]; wrong[v] {
			chosen[up[v].edge] = true
			wrong[up[v].to] = !wrong[up[v].to]
		}
	}
	if wrong[0] {
		return []int{-1}
	}
	result := []int{}
	for i, used := range chosen {
		if used {
			result = append(result, i)
		}
	}
	return result
}
