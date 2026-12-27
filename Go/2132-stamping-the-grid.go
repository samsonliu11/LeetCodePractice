// Time: O(mn)
// Space: O(mn)
// Topic: Prefix Sum, Difference Array, Matrix

func possibleToStamp(grid [][]int, stampHeight int, stampWidth int) bool {
	rows, cols := len(grid), len(grid[0])
	table := func() [][]int {
		t := make([][]int, rows+2)
		for i := range t {
			t[i] = make([]int, cols+2)
		}
		return t
	}
	// occupied is a prefix count and stamps a difference array, both shifted by one cell.
	occupied, stamps := table(), table()
	for r := 1; r <= rows; r++ {
		for c := 1; c <= cols; c++ {
			occupied[r][c] = grid[r-1][c-1] + occupied[r-1][c] + occupied[r][c-1] - occupied[r-1][c-1]
			// Place a stamp with its lower right corner here if it covers empty cells only.
			top, left := r-stampHeight, c-stampWidth
			if top >= 0 && left >= 0 && occupied[r][c]-occupied[top][c]-occupied[r][left]+occupied[top][left] == 0 {
				stamps[top+1][left+1]++
				stamps[top+1][c+1]--
				stamps[r+1][left+1]--
				stamps[r+1][c+1]++
			}
		}
	}
	for r := 1; r <= rows; r++ {
		for c := 1; c <= cols; c++ {
			stamps[r][c] += stamps[r-1][c] + stamps[r][c-1] - stamps[r-1][c-1]
			if grid[r-1][c-1] == 0 && stamps[r][c] == 0 {
				return false
			}
		}
	}
	return true
}
