// Time: O(2^n * n^3 + r), r = roads.length
// Space: O(n^2)
// Topic: Graph, Shortest Path, Bitmask, Enumeration

import "math"

func numberOfSets(n int, maxDistance int, roads [][]int) int {
	const far = math.MaxInt / 2
	type matrix [10][10]int
	var direct matrix
	for i := range direct {
		for j := range direct[i] {
			if i != j {
				direct[i][j] = far
			}
		}
	}
	for _, road := range roads {
		u, v, w := road[0], road[1], road[2]
		direct[u][v] = min(direct[u][v], w)
		direct[v][u] = direct[u][v]
	}
	count := 0
	for open := range 1 << n {
		distance := direct
		for k := range n {
			if open>>k&1 == 0 {
				continue
			}
			for i := range n {
				for j := range i {
					distance[i][j] = min(distance[i][j], distance[i][k]+distance[k][j])
					distance[j][i] = distance[i][j]
				}
			}
		}
		// Closed branches get distances as endpoints too, but only open ones are checked.
		valid := true
		for i := range n {
			for j := range i {
				if open>>i&1 == 1 && open>>j&1 == 1 && distance[i][j] > maxDistance {
					valid = false
				}
			}
		}
		if valid {
			count++
		}
	}
	return count
}
