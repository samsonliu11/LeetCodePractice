// Time: O((mn)^2)
// Space: O((mn)^2)
// Topic: 0-1 Breadth-First Search, Matrix

func minPushBox(grid [][]byte) int {
	rows, cols := len(grid), len(grid[0])
	cells := rows * cols
	player, box, target := 0, 0, 0
	for r, row := range grid {
		for c, x := range row {
			switch x {
			case 'S':
				player = r*cols + c
			case 'B':
				box = r*cols + c
			case 'T':
				target = r*cols + c
			}
		}
	}
	step := func(cell int, d [2]int) int {
		r, c := cell/cols+d[0], cell%cols+d[1]
		if r < 0 || r == rows || c < 0 || c == cols || grid[r][c] == '#' {
			return -1
		}
		return r*cols + c
	}
	// Walking is free and pushing costs one, so finish all states of a push count first.
	settled := make([]bool, cells*cells)
	level := []int{box*cells + player}
	for pushes := 0; len(level) > 0; pushes++ {
		var next []int
		for len(level) > 0 {
			state := level[len(level)-1]
			level = level[:len(level)-1]
			if settled[state] {
				continue
			}
			settled[state] = true
			at, who := state/cells, state%cells
			if at == target {
				return pushes
			}
			for _, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
				to := step(who, d)
				if to < 0 {
					continue
				}
				if to != at {
					level = append(level, at*cells+to)
				} else if beyond := step(at, d); beyond >= 0 {
					next = append(next, beyond*cells+at)
				}
			}
		}
		level = next
	}
	return -1
}
