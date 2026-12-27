// Time: O(V log log V + (n + q) * log n), where V bounds the values
// Space: O(V + n + q)
// Topic: Segment Tree, Heap, Number Theory

import (
	"container/heap"
	"math/bits"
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

func maximumCount(nums []int, queries [][]int) []int {
	const limit = 100001
	composite := make([]bool, limit)
	composite[1] = true
	for p := 2; p*p < limit; p++ {
		if !composite[p] {
			for m := p * p; m < limit; m += p {
				composite[m] = true
			}
		}
	}
	n := len(nums)
	nums = slices.Clone(nums)

	// Each tree entry is the maximum of its range, including the increments stored there.
	size := 1 << bits.Len(uint(n-1))
	top, extra := make([]int, 2*size), make([]int, 2*size)
	var add func(node, low, high, from, to, x int)
	add = func(node, low, high, from, to, x int) {
		if to <= low || high <= from {
			return
		}
		if from <= low && high <= to {
			top[node] += x
			extra[node] += x
			return
		}
		middle := (low + high) / 2
		add(2*node, low, middle, from, to, x)
		add(2*node+1, middle, high, from, to, x)
		top[node] = extra[node] + max(top[2*node], top[2*node+1])
	}

	// A prime counts twice for every split strictly after its first and up to its last index.
	first, last := make([]minHeap, limit), make([]minHeap, limit)
	distinct := 0
	account := func(p, sign int) {
		for first[p].Len() > 0 && nums[first[p].IntSlice[0]] != p {
			heap.Pop(&first[p])
		}
		for last[p].Len() > 0 && nums[-last[p].IntSlice[0]] != p {
			heap.Pop(&last[p])
		}
		if first[p].Len() > 0 {
			distinct += sign
			add(1, 0, size, first[p].IntSlice[0]+1, 1-last[p].IntSlice[0], sign)
		}
	}
	for i, x := range nums {
		if !composite[x] {
			heap.Push(&first[x], i)
			heap.Push(&last[x], -i)
		}
	}
	for p := range first {
		account(p, 1)
	}
	answer := make([]int, len(queries))
	for i, q := range queries {
		at, before, after := q[0], nums[q[0]], q[1]
		if before != after {
			if !composite[before] {
				account(before, -1)
			}
			if !composite[after] {
				account(after, -1)
				heap.Push(&first[after], at)
				heap.Push(&last[after], -at)
			}
			nums[at] = after
			if !composite[before] {
				account(before, 1)
			}
			if !composite[after] {
				account(after, 1)
			}
		}
		answer[i] = distinct + top[1]
	}
	return answer
}
