// Time: O(mn * log(mn))
// Space: O(mn)
// Topic: Graph, Shortest Path, Heap, Matrix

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

func minimumTime(grid [][]int) int {
	if grid[0][1] > 1 && grid[1][0] > 1 {
		return -1
	}
	rows, cols := len(grid), len(grid[0])
	cells := rows * cols
	seen := make([]bool, cells)
	seen[0] = true
	queue := &minHeap{}
	heap.Push(queue, 0)
	for {
		item := heap.Pop(queue).(int)
		now, r, c := item/cells, item%cells/cols, item%cells%cols
		if r == rows-1 && c == cols-1 {
			return now
		}
		for _, next := range [4][2]int{{r - 1, c}, {r + 1, c}, {r, c - 1}, {r, c + 1}} {
			x, y := next[0], next[1]
			if x < 0 || x == rows || y < 0 || y == cols || seen[x*cols+y] {
				continue
			}
			seen[x*cols+y] = true
			// Stepping back and forth passes time two seconds at a time, so parity is preserved.
			at := now + 1
			if wait := grid[x][y] - at; wait > 0 {
				at += wait + wait%2
			}
			heap.Push(queue, at*cells+x*cols+y)
		}
	}
}
