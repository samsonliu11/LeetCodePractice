// Time: O(mn)
// Space: O(mn)
// Topic: Matrix, Breadth-First Search, Shortest Path

func minimumObstacles(grid [][]int) int {
	rows, cols := len(grid), len(grid[0])
	seen := make([]bool, rows*cols)
	seen[0] = true
	current, next := []int{0}, []int{}
	// Cells of one cost level are explored together; obstacles open the next level.
	for removed := 0; ; removed++ {
		for len(current) > 0 {
			at := current[len(current)-1]
			current = current[:len(current)-1]
			r, c := at/cols, at%cols
			if at == rows*cols-1 {
				return removed
			}
			for _, d := range [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
				y, x := r+d[0], c+d[1]
				if y < 0 || y >= rows || x < 0 || x >= cols || seen[y*cols+x] {
					continue
				}
				seen[y*cols+x] = true
				if grid[y][x] == 0 {
					current = append(current, y*cols+x)
				} else {
					next = append(next, y*cols+x)
				}
			}
		}
		current, next = next, current
	}
}
