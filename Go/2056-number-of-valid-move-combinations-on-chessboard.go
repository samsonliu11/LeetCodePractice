// Time: O(d^n * n * s), where d <= 28 counts the moves of a piece and s = 8 is the board size
// Space: O(n * d)
// Topic: Backtracking, Simulation

func countCombinations(pieces []string, positions [][]int) int {
	type move struct{ r, c, dr, dc, steps int }
	place := func(m move, second int) (int, int) {
		travelled := min(second, m.steps)
		return m.r + m.dr*travelled, m.c + m.dc*travelled
	}
	compatible := func(a, b move) bool {
		for second := 1; second <= max(a.steps, b.steps); second++ {
			r1, c1 := place(a, second)
			if r2, c2 := place(b, second); r1 == r2 && c1 == c2 {
				return false
			}
		}
		return true
	}
	var chosen []move
	var assign func(i int) int
	assign = func(i int) int {
		if i == len(pieces) {
			return 1
		}
		count := 0
		try := func(m move) {
			for _, other := range chosen {
				if !compatible(m, other) {
					return
				}
			}
			chosen = append(chosen, m)
			count += assign(i + 1)
			chosen = chosen[:len(chosen)-1]
		}
		r, c := positions[i][0], positions[i][1]
		try(move{r: r, c: c})
		for dr := -1; dr <= 1; dr++ {
			for dc := -1; dc <= 1; dc++ {
				straight := dr == 0 || dc == 0
				if dr == 0 && dc == 0 || pieces[i] == "rook" && !straight || pieces[i] == "bishop" && straight {
					continue
				}
				for steps := 1; ; steps++ {
					m := move{r, c, dr, dc, steps}
					if x, y := place(m, steps); x < 1 || x > 8 || y < 1 || y > 8 {
						break
					}
					try(m)
				}
			}
		}
		return count
	}
	return assign(0)
}
