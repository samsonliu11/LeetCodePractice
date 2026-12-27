// Time: O(n + log n * log M), where M is the largest value
// Space: O(n)
// Topic: Heap, Math, Greedy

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

func isPossible(target []int) bool {
	h := &maxHeap{slices.Clone(target)}
	heap.Init(h)
	total := 0
	for _, x := range target {
		total += x
	}
	// The largest element was written last. Undoing it subtracts the sum of the others, and
	// the remainder skips all consecutive steps on the same index.
	for h.IntSlice[0] > 1 {
		largest := h.IntSlice[0]
		others := total - largest
		if others == 1 {
			return true
		}
		if others == 0 || largest <= others || largest%others == 0 {
			return false
		}
		total = others + largest%others
		h.IntSlice[0] = largest % others
		heap.Fix(h, 0)
	}
	return true
}
