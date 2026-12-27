// Time: O((n + k) * log n)
// Space: O(n log n)
// Topic: Heap, Sparse Table, Greedy

import (
	"container/heap"
	"math/bits"
)

type choice struct{ value, left, right int }
type choiceHeap []choice

func (h choiceHeap) Len() int           { return len(h) }
func (h choiceHeap) Less(i, j int) bool { return h[i].value > h[j].value }
func (h choiceHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *choiceHeap) Push(x any)        { *h = append(*h, x.(choice)) }
func (h *choiceHeap) Pop() any {
	old := *h
	x := old[len(old)-1]
	*h = old[:len(old)-1]
	return x
}

func maxTotalValue(nums []int, k int) int64 {
	n := len(nums)
	highest, lowest := [][]int{nums}, [][]int{nums}
	for width := 1; 2*width <= n; width *= 2 {
		j := len(highest) - 1
		up, down := make([]int, n-2*width+1), make([]int, n-2*width+1)
		for i := range up {
			up[i] = max(highest[j][i], highest[j][i+width])
			down[i] = min(lowest[j][i], lowest[j][i+width])
		}
		highest, lowest = append(highest, up), append(lowest, down)
	}
	spread := func(left, right int) int {
		j := bits.Len(uint(right-left+1)) - 1
		end := right + 1 - 1<<j
		return max(highest[j][left], highest[j][end]) - min(lowest[j][left], lowest[j][end])
	}
	// Shrinking a subarray never raises its value, so each left end offers its longest one first.
	h := make(choiceHeap, n)
	for i := range h {
		h[i] = choice{spread(i, n-1), i, n - 1}
	}
	heap.Init(&h)
	total := 0
	for range k {
		best := h[0]
		total += best.value
		if best.right > best.left {
			h[0] = choice{spread(best.left, best.right-1), best.left, best.right - 1}
			heap.Fix(&h, 0)
		} else {
			heap.Pop(&h)
		}
	}
	return int64(total)
}
