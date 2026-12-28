// Time: O(nm)
// Space: O(nm)
// Topic: Matrix, Dynamic Programming

func lenOfVDiagonal(grid [][]int) int {
	rows, cols := len(grid), len(grid[0])
	directions := [4][2]int{{1, 1}, {1, -1}, {-1, -1}, {-1, 1}}
	// head counts a straight run from a 1 up to the cell, tail a run that continues from it.
	head, tail := make([]int16, rows*cols), make([]int16, rows*cols)
	at := func(r, c int) int {
		if r < 0 || r >= rows || c < 0 || c >= cols {
			return -1
		}
		return r*cols + c
	}
	best := 0
	for i, d := range directions {
		turn := directions[(i+1)%4]
		for step := range rows * cols {
			r, c := step/cols, step%cols
			// Visit the predecessor row first.
			if d[0] < 0 {
				r = rows - 1 - r
			}
			here, value := r*cols+c, grid[r][c]
			head[here] = 0
			if value == 1 {
				head[here] = 1
			} else if p := at(r-d[0], c-d[1]); p >= 0 && head[p] > 0 {
				before := grid[r-d[0]][c-d[1]]
				if value == 2 && before < 2 || value == 0 && before == 2 {
					head[here] = head[p] + 1
				}
			}
			best = max(best, int(head[here]))
		}
		for step := range rows * cols {
			r, c := step/cols, step%cols
			if turn[0] > 0 {
				r = rows - 1 - r
			}
			here, value := r*cols+c, grid[r][c]
			tail[here] = 0
			if value == 1 {
				continue
			}
			tail[here] = 1
			if p := at(r+turn[0], c+turn[1]); p >= 0 && grid[r+turn[0]][c+turn[1]] == 2-value {
				tail[here] = tail[p] + 1
			}
			if head[here] > 0 {
				best = max(best, int(head[here]+tail[here])-1)
			}
		}
	}
	return best
}
