// Time: O((mn)^2)
// Space: O(mn)
// Topic: Depth-First Search, Matrix, Connectivity

func minDays(grid [][]int) int {
	rows, cols := len(grid), len(grid[0])
	// connected reports whether exactly one island remains without the given cell.
	connected := func(removed int) bool {
		visited := make([]bool, rows*cols)
		land := func(r, c int) bool {
			return r >= 0 && r < rows && c >= 0 && c < cols && grid[r][c] == 1 && r*cols+c != removed
		}
		var flood func(r, c int)
		flood = func(r, c int) {
			if land(r, c) && !visited[r*cols+c] {
				visited[r*cols+c] = true
				flood(r+1, c)
				flood(r-1, c)
				flood(r, c+1)
				flood(r, c-1)
			}
		}
		islands := 0
		for cell := range visited {
			if land(cell/cols, cell%cols) && !visited[cell] {
				islands++
				flood(cell/cols, cell%cols)
			}
		}
		return islands == 1
	}
	if !connected(-1) {
		return 0
	}
	for cell := range rows * cols {
		if grid[cell/cols][cell%cols] == 1 && !connected(cell) {
			return 1
		}
	}
	// Some corner of the island has at most two neighbors; removing those isolates it.
	return 2
}
