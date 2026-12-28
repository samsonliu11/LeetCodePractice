// Time: O(mn * (m + n)^2)
// Space: O(mn)
// Topic: Matrix, Enumeration

func minimumSum(grid [][]int) int {
	turned := make([][]int, len(grid[0]))
	for c := range turned {
		turned[c] = make([]int, len(grid))
		for r := range grid {
			turned[c][r] = grid[r][c]
		}
	}
	return min(splitRows(grid), splitRows(turned))
}

// splitRows covers the ones with three boxes separated by at least one full horizontal cut.
func splitRows(grid [][]int) int {
	rows, cols := len(grid), len(grid[0])
	box := func(top, bottom, left, right int) int {
		minRow, maxRow, minCol, maxCol := rows, -1, cols, -1
		for r := top; r < bottom; r++ {
			for c := left; c < right; c++ {
				if grid[r][c] == 1 {
					minRow, maxRow = min(minRow, r), r
					minCol, maxCol = min(minCol, c), max(maxCol, c)
				}
			}
		}
		if maxRow < 0 {
			return 0
		}
		return (maxRow - minRow + 1) * (maxCol - minCol + 1)
	}
	// An empty part is harmless: a box holding several ones can always be cut in two for free.
	best := rows * cols
	for cut := 1; cut < rows; cut++ {
		above, below := box(0, cut, 0, cols), box(cut, rows, 0, cols)
		for second := cut + 1; second < rows; second++ {
			best = min(best, above+box(cut, second, 0, cols)+box(second, rows, 0, cols))
		}
		for c := 1; c < cols; c++ {
			best = min(best,
				above+box(cut, rows, 0, c)+box(cut, rows, c, cols),
				below+box(0, cut, 0, c)+box(0, cut, c, cols))
		}
	}
	return best
}
