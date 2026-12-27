// Time: O(n^3)
// Space: O(n^2)
// Topic: Graph, Topological Sort, Game Theory

func catMouseGame(graph [][]int) int {
	const mouseWins, catWins = 1, 2
	type state struct{ mouse, cat, turn int }
	n := len(graph)
	result := make([][][2]int, n)
	options := make([][][2]int, n)
	for m := range result {
		result[m] = make([][2]int, n)
		options[m] = make([][2]int, n)
		for c := range options[m] {
			options[m][c] = [2]int{len(graph[m]), len(graph[c])}
		}
	}
	for _, c := range graph[0] {
		for m := range options {
			options[m][c][1]--
		}
	}

	var queue []state
	settle := func(s state, winner int) {
		if result[s.mouse][s.cat][s.turn] == 0 {
			result[s.mouse][s.cat][s.turn] = winner
			queue = append(queue, s)
		}
	}
	for v := 1; v < n; v++ {
		for turn := range 2 {
			settle(state{0, v, turn}, mouseWins)
			settle(state{v, v, turn}, catWins)
		}
	}
	// Propagate decided outcomes backwards; states never reached are draws.
	for head := 0; head < len(queue); head++ {
		s := queue[head]
		winner := result[s.mouse][s.cat][s.turn]
		mover := 1 - s.turn
		from := s.mouse
		if mover == 1 {
			from = s.cat
		}
		for _, p := range graph[from] {
			prev := state{p, s.cat, mover}
			if mover == 1 {
				if p == 0 {
					continue
				}
				prev = state{s.mouse, p, mover}
			}
			options[prev.mouse][prev.cat][mover]--
			if winner == mover+1 || options[prev.mouse][prev.cat][mover] == 0 {
				settle(prev, winner)
			}
		}
	}
	return result[1][2][0]
}
