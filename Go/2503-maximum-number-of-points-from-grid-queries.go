// Time: O(mn * log(mn) + q * log(mn))
// Space: O(mn)
// Topic: Heap, Matrix, Binary Search

import (
	"container/heap"
	"sort"
)

type minHeap struct{ sort.IntSlice }

func (h *minHeap) Push(x any) { h.IntSlice = append(h.IntSlice, x.(int)) }
func (h *minHeap) Pop() any {
	last := len(h.IntSlice) - 1
	x := h.IntSlice[last]
	h.IntSlice = h.IntSlice[:last]
	return x
}

func maxPoints(grid [][]int, queries []int) []int {
	rows, cols := len(grid), len(grid[0])
	cells := rows * cols
	seen := make([]bool, cells)
	seen[0] = true
	frontier := &minHeap{}
	heap.Push(frontier, grid[0][0]*cells)
	// barrier lists, in ascending order, the largest value that must be exceeded to reach each cell.
	barrier := make([]int, 0, cells)
	highest := 0
	for frontier.Len() > 0 {
		item := heap.Pop(frontier).(int)
		highest = max(highest, item/cells)
		barrier = append(barrier, highest)
		r, c := item%cells/cols, item%cells%cols
		for _, next := range [4][2]int{{r - 1, c}, {r + 1, c}, {r, c - 1}, {r, c + 1}} {
			x, y := next[0], next[1]
			if x >= 0 && x < rows && y >= 0 && y < cols && !seen[x*cols+y] {
				seen[x*cols+y] = true
				heap.Push(frontier, grid[x][y]*cells+x*cols+y)
			}
		}
	}
	answer := make([]int, len(queries))
	for i, q := range queries {
		answer[i] = sort.SearchInts(barrier, q)
	}
	return answer
}
