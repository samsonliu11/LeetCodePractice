// Time: O(3^(mn))
// Space: O(mn)
// Topic: Matrix, Backtracking, Bit Manipulation

func uniquePathsIII(grid [][]int) int {
	rows, cols := len(grid), len(grid[0])
	start, end, open := 0, 0, 0
	for i := range rows * cols {
		switch grid[i/cols][i%cols] {
		case -1:
			continue
		case 1:
			start = i
		case 2:
			end = i
		}
		open |= 1 << i
	}
	// left holds the cells that still have to be visited.
	var walk func(at, left int) int
	walk = func(at, left int) int {
		if at == end {
			if left == 0 {
				return 1
			}
			return 0
		}
		count := 0
		step := func(allowed bool, to int) {
			if allowed && left>>to&1 == 1 {
				count += walk(to, left&^(1<<to))
			}
		}
		step(at%cols > 0, at-1)
		step(at%cols < cols-1, at+1)
		step(at >= cols, at-cols)
		step(at < (rows-1)*cols, at+cols)
		return count
	}
	return walk(start, open&^(1<<start))
}
