// Time: O(n + e)
// Space: O(n)
// Topic: Graph, Greedy

func isPossible(n int, edges [][]int) bool {
	odd := make([]bool, n+1)
	for _, e := range edges {
		odd[e[0]] = !odd[e[0]]
		odd[e[1]] = !odd[e[1]]
	}
	var bad []int
	for v := 1; v <= n; v++ {
		if odd[v] {
			bad = append(bad, v)
		}
	}
	if len(bad) > 4 {
		return false
	}

	// Only edges that touch an odd vertex matter from here on.
	var linked [4][]bool
	for i, v := range bad {
		linked[i] = make([]bool, n+1)
		for _, e := range edges {
			if e[0] == v {
				linked[i][e[1]] = true
			} else if e[1] == v {
				linked[i][e[0]] = true
			}
		}
	}
	free := func(i, j int) bool { return !linked[i][bad[j]] }
	switch len(bad) {
	case 0:
		return true
	case 2:
		if free(0, 1) {
			return true
		}
		for v := 1; v <= n; v++ {
			if v != bad[0] && v != bad[1] && !linked[0][v] && !linked[1][v] {
				return true
			}
		}
		return false
	default:
		return free(0, 1) && free(2, 3) || free(0, 2) && free(1, 3) || free(0, 3) && free(1, 2)
	}
}
