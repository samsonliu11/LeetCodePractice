// Time: O(kmn)
// Space: O(mn)
// Topic: Matrix, Dynamic Programming, Shortest Path

import "math"

func minCost(grid [][]int, k int) int {
	const unreached = math.MaxInt / 2
	rows, cols := len(grid), len(grid[0])
	best, next := make([]int, rows*cols), make([]int, rows*cols)
	for i := range best {
		best[i] = unreached
	}
	best[0] = grid[0][0]
	// Each round extends the paths found so far by one straight run in any direction.
	sweep := func(start, step, count int) {
		run := unreached
		for i, at := 0, start; i < count; i, at = i+1, at+step {
			if i > 0 {
				run += grid[at/cols][at%cols]
				next[at] = min(next[at], run)
			}
			run = min(run, best[at])
		}
	}
	for range k + 1 {
		copy(next, best)
		for r := range rows {
			sweep(r*cols, 1, cols)
			sweep((r+1)*cols-1, -1, cols)
		}
		for c := range cols {
			sweep(c, cols, rows)
			sweep((rows-1)*cols+c, -cols, rows)
		}
		best, next = next, best
	}
	if best[rows*cols-1] >= unreached {
		return -1
	}
	return best[rows*cols-1]
}
