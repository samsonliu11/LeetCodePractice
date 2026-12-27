// Time: O(n)
// Space: O(n)
// Topic: Tree, Breadth-First Search, Probability

func frogPosition(n int, edges [][]int, t int, target int) float64 {
	adjacent := make([][]int, n+1)
	for _, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], e[1])
		adjacent[e[1]] = append(adjacent[e[1]], e[0])
	}
	var reach func(v, from, left int, chance float64) float64
	reach = func(v, from, left int, chance float64) float64 {
		choices := len(adjacent[v])
		if from != 0 {
			choices--
		}
		if v == target {
			// The frog stays only when time is up or nothing is left to visit.
			if left == 0 || choices == 0 {
				return chance
			}
			return 0
		}
		if left > 0 {
			for _, u := range adjacent[v] {
				if u != from {
					if p := reach(u, v, left-1, chance/float64(choices)); p > 0 {
						return p
					}
				}
			}
		}
		return 0
	}
	return reach(1, 0, t, 1)
}
