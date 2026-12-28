// Time: O(c^2 * (rows + cols)), c = rows * cols
// Space: O(c^2)
// Topic: Graph, Breadth-First Search, Game Theory

func canMouseWin(grid []string, catJump int, mouseJump int) bool {
	rows, cols := len(grid), len(grid[0])
	cells := rows * cols
	var mouse, cat, food int
	for i := range cells {
		switch grid[i/cols][i%cols] {
		case 'M':
			mouse = i
		case 'C':
			cat = i
		case 'F':
			food = i
		}
	}
	// Moves are symmetric, so one list serves as both successors and predecessors.
	moves := func(jump int) [][]int {
		reach := make([][]int, cells)
		for i := range reach {
			r, c := i/cols, i%cols
			if grid[r][c] == '#' {
				continue
			}
			reach[i] = append(reach[i], i)
			for _, d := range [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
				for k := 1; k <= jump; k++ {
					y, x := r+k*d[0], c+k*d[1]
					if y < 0 || y >= rows || x < 0 || x >= cols || grid[y][x] == '#' {
						break
					}
					reach[i] = append(reach[i], y*cols+x)
				}
			}
		}
		return reach
	}
	catMoves, mouseMoves := moves(catJump), moves(mouseJump)

	// Expand the positions from which Mouse can force a win; everything else belongs to Cat.
	type state struct {
		mouse, cat int
		catTurn    bool
	}
	won := map[state]bool{}
	var queue []state
	push := func(s state) {
		if !won[s] {
			won[s] = true
			queue = append(queue, s)
		}
	}
	for c := range cells {
		if c != food && grid[c/cols][c%cols] != '#' {
			push(state{food, c, true})
		}
	}
	safe := make([]int, cells*cells)
	for head := 0; head < len(queue); head++ {
		s := queue[head]
		if s.catTurn {
			for _, m := range mouseMoves[s.mouse] {
				if m != s.cat && m != food {
					push(state{m, s.cat, false})
				}
			}
			continue
		}
		for _, c := range catMoves[s.cat] {
			if c == s.mouse || c == food {
				continue
			}
			// Cat is lost only when each of its moves leads to a winning position for Mouse.
			at := s.mouse*cells + c
			if safe[at]++; safe[at] == len(catMoves[c]) {
				push(state{s.mouse, c, true})
			}
		}
	}
	return won[state{mouse, cat, false}]
}
