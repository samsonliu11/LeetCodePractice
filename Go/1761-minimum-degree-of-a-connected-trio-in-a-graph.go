// Time: O(n^3)
// Space: O(n^2)
// Topic: Graph, Enumeration

import "math"

func minTrioDegree(n int, edges [][]int) int {
	degree := make([]int, n+1)
	adjacent := make([][]bool, n+1)
	for i := range adjacent {
		adjacent[i] = make([]bool, n+1)
	}
	for _, e := range edges {
		a, b := min(e[0], e[1]), max(e[0], e[1])
		adjacent[a][b] = true
		degree[a]++
		degree[b]++
	}
	best := math.MaxInt
	for a := 1; a <= n; a++ {
		for b := a + 1; b <= n; b++ {
			// Every member already spends two edges inside the trio.
			partial := degree[a] + degree[b] - 6
			if !adjacent[a][b] || partial+2 >= best {
				continue
			}
			fromA, fromB := adjacent[a], adjacent[b]
			for c := b + 1; c <= n; c++ {
				if fromA[c] && fromB[c] {
					best = min(best, partial+degree[c])
				}
			}
		}
	}
	if best == math.MaxInt {
		return -1
	}
	return best
}
