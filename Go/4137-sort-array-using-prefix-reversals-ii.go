// Time: O(n! * p * (n + log(n!))), p = pre.length
// Space: O(n! * p)
// Topic: Array, Graph, Shortest Path, Heap

import (
	"container/heap"
	"slices"
)

func sortArray(nums []int, pre []int, cost []int) int {
	// Three bits per element, the first element lowest.
	const width = 3
	encode := func(row []int) int {
		code := 0
		for i, x := range row {
			code |= x << (width * i)
		}
		return code
	}
	start := encode(nums)
	ordered := slices.Clone(nums)
	slices.Sort(ordered)
	goal := encode(ordered)
	const codeBits = 24
	best := map[int]int{start: 0}
	queue := &codes{start}
	for queue.Len() > 0 {
		top := heap.Pop(queue).(int)
		spent, code := top>>codeBits, top&(1<<codeBits-1)
		if code == goal {
			return spent
		}
		if spent > best[code] {
			continue
		}
		for i, size := range pre {
			// Move the prefix over digit by digit in reverse order.
			prefix, rest := 0, code
			for range size {
				prefix = prefix<<width | rest&(1<<width-1)
				rest >>= width
			}
			next, total := rest<<(width*size)|prefix, spent+cost[i]
			if known, found := best[next]; !found || total < known {
				best[next] = total
				heap.Push(queue, total<<codeBits|next)
			}
		}
	}
	return -1
}

type codes []int

func (h codes) Len() int           { return len(h) }
func (h codes) Less(i, j int) bool { return h[i] < h[j] }
func (h codes) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *codes) Push(x any)        { *h = append(*h, x.(int)) }
func (h *codes) Pop() any {
	old := *h
	last := old[len(old)-1]
	*h = old[:len(old)-1]
	return last
}
