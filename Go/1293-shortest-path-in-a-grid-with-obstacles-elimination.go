// Time: O(mnk)
// Space: O(mn)
// Topic: Breadth-First Search, Matrix

func shortestPath(grid [][]int, k int) int {
	rows, cols := len(grid), len(grid[0])
	// Enough eliminations for any direct path.
	if k >= rows+cols-3 {
		return rows + cols - 2
	}
	type state struct{ r, c, left int }
	// most[r][c] is the largest number of eliminations left on any earlier visit, plus one.
	most := make([][]int, rows)
	for r := range most {
		most[r] = make([]int, cols)
	}
	most[0][0] = k + 1
	level := []state{{0, 0, k}}
	for steps := 0; len(level) > 0; steps++ {
		var next []state
		for _, s := range level {
			if s.r == rows-1 && s.c == cols-1 {
				return steps
			}
			for _, d := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
				r, c := s.r+d[0], s.c+d[1]
				if r < 0 || r == rows || c < 0 || c == cols {
					continue
				}
				if left := s.left - grid[r][c]; left+1 > most[r][c] {
					most[r][c] = left + 1
					next = append(next, state{r, c, left})
				}
			}
		}
		level = next
	}
	return -1
}
