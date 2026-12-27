// Time: O(mn log(mn))
// Space: O(mn)
// Topic: Sorting, Dynamic Programming, Matrix

import "slices"

func maxIncreasingCells(mat [][]int) int {
	const offset = 100_000
	rows, cols := len(mat), len(mat[0])
	cells := rows * cols
	// Each key packs a value and its cell, which makes sorting cheap.
	order := make([]int, 0, cells)
	for r, row := range mat {
		for c, x := range row {
			order = append(order, (x+offset)*cells+r*cols+c)
		}
	}
	slices.Sort(order)
	// The longest path ending in each row and column, over smaller values only.
	rowBest, colBest := make([]int, rows), make([]int, cols)
	length := make([]int, cells)
	for start, end := 0, 0; start < cells; start = end {
		for ; end < cells && order[end]/cells == order[start]/cells; end++ {
			cell := order[end] % cells
			length[end] = 1 + max(rowBest[cell/cols], colBest[cell%cols])
		}
		// Equal cells must not extend each other, so publish the group afterwards.
		for i := start; i < end; i++ {
			cell := order[i] % cells
			rowBest[cell/cols] = max(rowBest[cell/cols], length[i])
			colBest[cell%cols] = max(colBest[cell%cols], length[i])
		}
	}
	return slices.Max(rowBest)
}
