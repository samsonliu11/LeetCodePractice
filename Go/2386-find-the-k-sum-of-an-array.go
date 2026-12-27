// Time: O(n log n + k log k)
// Space: O(n + k)
// Topic: Heap, Sorting, Greedy

import (
	"container/heap"
	"slices"
)

type loss struct{ sum, last int }
type lossHeap []loss

func (h lossHeap) Len() int           { return len(h) }
func (h lossHeap) Less(i, j int) bool { return h[i].sum < h[j].sum }
func (h lossHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *lossHeap) Push(x any)        { *h = append(*h, x.(loss)) }
func (h *lossHeap) Pop() any {
	old := *h
	x := old[len(old)-1]
	*h = old[:len(old)-1]
	return x
}

func kSum(nums []int, k int) int64 {
	// Start from the sum of all positive values. Dropping a positive or adding a negative value
	// loses its magnitude, so the task is to find the k-th smallest subset sum of magnitudes.
	top := 0
	sizes := make([]int, len(nums))
	for i, x := range nums {
		top += max(x, 0)
		sizes[i] = max(x, -x)
	}
	slices.Sort(sizes)
	current := loss{0, -1}
	h := &lossHeap{{sizes[0], 0}}
	// Every subset arises once by extending past its largest index or by shifting that index.
	for range k - 1 {
		current = heap.Pop(h).(loss)
		if next := current.last + 1; next < len(sizes) {
			heap.Push(h, loss{current.sum + sizes[next], next})
			heap.Push(h, loss{current.sum + sizes[next] - sizes[current.last], next})
		}
	}
	return int64(top - current.sum)
}
