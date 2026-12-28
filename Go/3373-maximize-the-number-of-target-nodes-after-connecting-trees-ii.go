// Time: O(n + m)
// Space: O(n + m)
// Topic: Tree, Bipartite Graph, Breadth-First Search

func maxTargetNodes(edges1 [][]int, edges2 [][]int) []int {
	color, sizes := twoColor(edges1)
	_, other := twoColor(edges2)
	// The added edge can lead to either side of the second tree.
	extra := max(other[0], other[1])
	for v, side := range color {
		color[v] = sizes[side] + extra
	}
	return color
}

// twoColor returns the depth parity of every node and the size of both classes.
func twoColor(edges [][]int) ([]int, [2]int) {
	n := len(edges) + 1
	start := make([]int, n+2)
	for _, e := range edges {
		start[e[0]+2]++
		start[e[1]+2]++
	}
	for i := 2; i < len(start); i++ {
		start[i] += start[i-1]
	}
	neighbors := make([]int, 2*len(edges))
	for _, e := range edges {
		neighbors[start[e[0]+1]] = e[1]
		start[e[0]+1]++
		neighbors[start[e[1]+1]] = e[0]
		start[e[1]+1]++
	}
	color := make([]int, n)
	for v := range color {
		color[v] = -1
	}
	color[0] = 0
	queue := make([]int, 1, n)
	var sizes [2]int
	for head := 0; head < len(queue); head++ {
		v := queue[head]
		sizes[color[v]]++
		for _, u := range neighbors[start[v]:start[v+1]] {
			if color[u] < 0 {
				color[u] = 1 - color[v]
				queue = append(queue, u)
			}
		}
	}
	return color, sizes
}
