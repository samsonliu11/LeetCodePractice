// Time: O(n^3)
// Space: O(n^2)
// Topic: Tree, Combinatorics, Depth-First Search

func countSubgraphsForEachDiameter(n int, edges [][]int) []int {
	adjacent := make([][]int, n)
	for _, e := range edges {
		a, b := e[0]-1, e[1]-1
		adjacent[a] = append(adjacent[a], b)
		adjacent[b] = append(adjacent[b], a)
	}
	distance := make([][]int, n)
	for source := range distance {
		distance[source] = make([]int, n)
		var walk func(v, from int)
		walk = func(v, from int) {
			for _, u := range adjacent[v] {
				if u != from {
					distance[source][u] = distance[source][v] + 1
					walk(u, v)
				}
			}
		}
		walk(source, -1)
	}

	// Each subtree is counted once, at the lexicographically smallest pair realizing its diameter.
	count := make([]int, n-1)
	for a := range n {
		for b := a + 1; b < n; b++ {
			d := distance[a][b]
			var ways func(v, from int) int
			ways = func(v, from int) int {
				if distance[a][v] > d || distance[a][v] == d && v < b || distance[b][v] > d || distance[b][v] == d && v < a {
					return 1
				}
				product := 1
				for _, u := range adjacent[v] {
					if u != from {
						product *= ways(u, v)
					}
				}
				// A subtree off the a-b path may also be left out, which is the only option above.
				if distance[a][v]+distance[b][v] > d {
					product++
				}
				return product
			}
			count[d-1] += ways(a, -1)
		}
	}
	return count
}
