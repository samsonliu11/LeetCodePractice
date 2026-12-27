// Time: O(n^2 * log k)
// Space: O(n)
// Topic: Heap, Greedy, Sliding Window

import (
	"container/heap"
	"math"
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

// offer keeps the k largest values and returns the change of their sum.
func (h *minHeap) offer(x, k int) int {
	if h.Len() < k {
		heap.Push(h, x)
		return x
	}
	if k == 0 || x <= h.IntSlice[0] {
		return 0
	}
	change := x - h.IntSlice[0]
	h.IntSlice[0] = x
	heap.Fix(h, 0)
	return change
}

func maxSum(nums []int, k int) int64 {
	n := len(nums)
	order := make([]int, n)
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return nums[b] - nums[a] })
	best := math.MinInt

	// A window that lacks at most k of the globally largest values of its size can hold them all.
	top := make([]int, n)
	sum := 0
	for size := 1; size <= n; size++ {
		added := order[size-1]
		top[added] = 1
		sum += nums[added]
		held := 0
		for i := range n {
			held += top[i]
			if i >= size {
				held -= top[i-size]
			}
			if i >= size-1 && held >= size-k {
				best = max(best, sum)
				break
			}
		}
	}

	// Otherwise exactly k swaps trade its smallest values for the largest ones outside.
	outside, gained := &minHeap{}, make([]int, n)
	inside := &minHeap{}
	for left := range n {
		outside.IntSlice = outside.IntSlice[:0]
		total := 0
		for _, x := range nums[:left] {
			total += outside.offer(x, k)
		}
		for right := n - 1; right >= left; right-- {
			gained[right] = total
			total += outside.offer(nums[right], k)
		}
		inside.IntSlice = inside.IntSlice[:0]
		kept := 0
		for right := left; right < n; right++ {
			// The heap of negated values holds the k smallest, whose removal adds its sum.
			kept += nums[right] + inside.offer(-nums[right], k)
			if size := right - left + 1; size >= k && n-size >= k {
				best = max(best, kept+gained[right])
			}
		}
	}
	return int64(best)
}
