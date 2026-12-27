// Time: O(mn log(mn))
// Space: O(mn)
// Topic: Sorting, Union Find, Greedy

import (
	"cmp"
	"slices"
)

func matrixRankTransform(matrix [][]int) [][]int {
	rows, cols := len(matrix), len(matrix[0])
	type cell struct{ value, row, col int32 }
	order := make([]cell, 0, rows*cols)
	answer := make([][]int, rows)
	for r, row := range matrix {
		answer[r] = make([]int, cols)
		for c, x := range row {
			order = append(order, cell{int32(x), int32(r), int32(c)})
		}
	}
	slices.SortFunc(order, func(a, b cell) int { return cmp.Compare(a.value, b.value) })

	// Lines are the rows followed by the columns. Equal cells join their two lines, and a joined
	// group ranks one above the highest rank seen on any of its lines.
	parent, highest := make([]int, rows+cols), make([]int, rows+cols)
	rank := make([]int, rows+cols)
	for i := range parent {
		parent[i] = i
	}
	root := func(i int) int {
		for parent[i] != i {
			parent[i] = parent[parent[i]]
			i = parent[i]
		}
		return i
	}
	for start, end := 0, 0; start < len(order); start = end {
		for end < len(order) && order[end].value == order[start].value {
			end++
		}
		group := order[start:end]
		for _, x := range group {
			a, b := root(int(x.row)), root(rows+int(x.col))
			parent[a] = b
			rank[b] = max(rank[a], rank[b])
		}
		for _, x := range group {
			r, c := int(x.row), int(x.col)
			answer[r][c] = rank[root(r)] + 1
			highest[r], highest[rows+c] = answer[r][c], answer[r][c]
		}
		// Undo the joins of the lines involved for the next value.
		for _, x := range group {
			for _, i := range [2]int{int(x.row), rows + int(x.col)} {
				parent[i], rank[i] = i, highest[i]
			}
		}
	}
	return answer
}
