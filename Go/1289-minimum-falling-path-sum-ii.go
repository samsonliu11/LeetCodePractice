// Time: O(n^2)
// Space: O(1)
// Topic: Dynamic Programming, Matrix

import "math"

func minFallingPathSum(grid [][]int) int {
	// Only the two cheapest path ends of the previous row can matter.
	best, second, column := 0, 0, -1
	for _, row := range grid {
		nextBest, nextSecond, nextColumn := math.MaxInt, math.MaxInt, -1
		for c, x := range row {
			if c == column {
				x += second
			} else {
				x += best
			}
			if x < nextBest {
				nextBest, nextSecond, nextColumn = x, nextBest, c
			} else {
				nextSecond = min(nextSecond, x)
			}
		}
		best, second, column = nextBest, nextSecond, nextColumn
	}
	return best
}
