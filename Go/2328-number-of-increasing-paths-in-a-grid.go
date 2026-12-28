// Time: O(mn)
// Space: O(mn)
// Topic: Matrix, Graph, Topological Sort, Dynamic Programming

func countPaths(grid [][]int) int {
	const mod = 1_000_000_007
	rows, cols := len(grid), len(grid[0])
	smaller := make([]int8, rows*cols)
	queue := make([]int, 0, rows*cols)
	directions := [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}
	for i := range smaller {
		r, c := i/cols, i%cols
		for _, d := range directions {
			y, x := r+d[0], c+d[1]
			if y >= 0 && y < rows && x >= 0 && x < cols && grid[y][x] < grid[r][c] {
				smaller[i]++
			}
		}
		if smaller[i] == 0 {
			queue = append(queue, i)
		}
	}
	// A cell is final once all smaller neighbors have pushed the paths that end at them.
	ending := make([]int, rows*cols)
	total := 0
	for head := 0; head < len(queue); head++ {
		at := queue[head]
		r, c := at/cols, at%cols
		count := (ending[at] + 1) % mod
		total += count
		for _, d := range directions {
			y, x := r+d[0], c+d[1]
			if y < 0 || y >= rows || x < 0 || x >= cols || grid[y][x] <= grid[r][c] {
				continue
			}
			to := y*cols + x
			ending[to] += count
			if smaller[to]--; smaller[to] == 0 {
				queue = append(queue, to)
			}
		}
	}
	return total % mod
}
