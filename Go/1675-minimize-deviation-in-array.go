// Time: O(n log n * log M), where M is the largest value
// Space: O(n)
// Topic: Heap, Greedy

import (
	"container/heap"
	"slices"
	"sort"
)

type maxHeap struct{ sort.IntSlice }

func (h maxHeap) Less(i, j int) bool { return h.IntSlice[i] > h.IntSlice[j] }
func (h *maxHeap) Push(x any)        { h.IntSlice = append(h.IntSlice, x.(int)) }
func (h *maxHeap) Pop() any {
	last := len(h.IntSlice) - 1
	x := h.IntSlice[last]
	h.IntSlice = h.IntSlice[:last]
	return x
}

func minimumDeviation(nums []int) int {
	// Double every odd number once, so that only halving the maximum remains useful.
	h := &maxHeap{slices.Clone(nums)}
	for i, x := range h.IntSlice {
		if x%2 == 1 {
			h.IntSlice[i] = 2 * x
		}
	}
	lowest := slices.Min(h.IntSlice)
	heap.Init(h)
	best := h.IntSlice[0] - lowest
	for h.IntSlice[0]%2 == 0 {
		h.IntSlice[0] /= 2
		lowest = min(lowest, h.IntSlice[0])
		heap.Fix(h, 0)
		best = min(best, h.IntSlice[0]-lowest)
	}
	return best
}
