// Time: O(n + m)
// Space: O(n + m)
// Topic: Tree, Depth-First Search, Greedy

func minimumDiameterAfterMerge(edges1 [][]int, edges2 [][]int) int {
	diameter := func(edges [][]int) int {
		adjacent := make([][]int, len(edges)+1)
		for _, e := range edges {
			adjacent[e[0]] = append(adjacent[e[0]], e[1])
			adjacent[e[1]] = append(adjacent[e[1]], e[0])
		}
		longest := 0
		var height func(v, from int) int
		height = func(v, from int) int {
			deepest := 0
			for _, u := range adjacent[v] {
				if u != from {
					h := height(u, v) + 1
					longest = max(longest, deepest+h)
					deepest = max(deepest, h)
				}
			}
			return deepest
		}
		height(0, -1)
		return longest
	}
	// Joining the centers minimizes the longest path through the new edge.
	a, b := diameter(edges1), diameter(edges2)
	return max(a, b, (a+1)/2+(b+1)/2+1)
}
