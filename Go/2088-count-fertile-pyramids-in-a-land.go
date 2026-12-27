// Time: O(mn)
// Space: O(n)
// Topic: Dynamic Programming, Matrix

import "slices"

func countPyramids(grid [][]int) int {
	total, cols := 0, len(grid[0])
	// sweep counts the pyramids whose base points toward the rows visited first.
	sweep := func(rows func(yield func(int, []int) bool)) {
		heights := make([]int, cols+2)
		for _, row := range rows {
			next := make([]int, cols+2)
			for c, fertile := range row {
				if fertile == 1 {
					// The columns are shifted by one so that the border has height 0.
					next[c+1] = 1 + min(heights[c], heights[c+1], heights[c+2])
					total += next[c+1] - 1
				}
			}
			heights = next
		}
	}
	sweep(slices.Backward(grid))
	sweep(slices.All(grid))
	return total
}
