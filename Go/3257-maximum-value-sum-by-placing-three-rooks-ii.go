// Time: O(mn)
// Space: O(m + n)
// Topic: Matrix, Greedy, Enumeration

import "math"

func maximumValueSum(board [][]int) int64 {
	type cell struct{ value, row, col int }
	// insert keeps list sorted by falling value and at most limit long.
	insert := func(list []cell, x cell, limit int) []cell {
		if len(list) == limit {
			if x.value <= list[limit-1].value {
				return list
			}
			list = list[:limit-1]
		}
		list = append(list, x)
		for i := len(list) - 1; i > 0 && list[i].value > list[i-1].value; i-- {
			list[i], list[i-1] = list[i-1], list[i]
		}
		return list
	}
	// The other two rooks block two cells of a line, so its three best are enough.
	columns := make([][3]cell, len(board[0]))
	filled := make([]int, len(board[0]))
	var line [3]cell
	for r, row := range board {
		best := line[:0]
		for c, value := range row {
			if len(best) < 3 || value > best[2].value {
				best = insert(best, cell{value, r, c}, 3)
			}
		}
		for _, x := range best {
			filled[x.col] = len(insert(columns[x.col][:filled[x.col]], x, 3))
		}
	}
	// Two rooks block at most ten of the remaining cells, so the best eleven are enough.
	var top []cell
	for c, column := range columns {
		for _, x := range column[:filled[c]] {
			top = insert(top, x, 11)
		}
	}
	answer := math.MinInt
	for i, a := range top {
		for j, b := range top[:i] {
			if a.row == b.row || a.col == b.col {
				continue
			}
			for _, c := range top[:j] {
				if c.row != a.row && c.row != b.row && c.col != a.col && c.col != b.col {
					answer = max(answer, a.value+b.value+c.value)
				}
			}
		}
	}
	return int64(answer)
}
