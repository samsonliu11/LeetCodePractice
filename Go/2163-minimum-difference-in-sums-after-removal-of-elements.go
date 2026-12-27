// Time: O(n log n)
// Space: O(n)
// Topic: Heap, Prefix Sum, Greedy

import (
	"container/heap"
	"slices"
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

func minimumDifference(nums []int) int64 {
	n := len(nums) / 3
	// head[i] is the sum of the n smallest values among the first n+i.
	head := make([]int, n+1)
	small := &minHeap{make([]int, n)}
	for i, x := range nums[:n] {
		small.IntSlice[i] = -x
		head[0] += x
	}
	heap.Init(small)
	for i, x := range nums[n : 2*n] {
		head[i+1] = head[i]
		if largest := -small.IntSlice[0]; x < largest {
			head[i+1] += x - largest
			small.IntSlice[0] = -x
			heap.Fix(small, 0)
		}
	}
	// tail is the sum of the n largest values from the current split onwards.
	large, tail := &minHeap{slices.Clone(nums[2*n:])}, 0
	for _, x := range large.IntSlice {
		tail += x
	}
	heap.Init(large)
	best := head[n] - tail
	for i := n - 1; i >= 0; i-- {
		if x := nums[n+i]; x > large.IntSlice[0] {
			tail += x - large.IntSlice[0]
			large.IntSlice[0] = x
			heap.Fix(large, 0)
		}
		best = min(best, head[i]-tail)
	}
	return int64(best)
}
