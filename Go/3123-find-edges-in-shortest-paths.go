// Time: O((n + e) * log n)
// Space: O(n + e)
// Topic: Graph, Shortest Path, Heap

import (
	"container/heap"
	"math"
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

func findAnswer(n int, edges [][]int) []bool {
	type arc struct{ to, weight, id int }
	adjacent := make([][]arc, n)
	for i, e := range edges {
		adjacent[e[0]] = append(adjacent[e[0]], arc{e[1], e[2], i})
		adjacent[e[1]] = append(adjacent[e[1]], arc{e[0], e[2], i})
	}
	distance := make([]int, n)
	for v := range distance {
		distance[v] = math.MaxInt
	}
	distance[0] = 0
	queue := &minHeap{}
	heap.Push(queue, 0)
	for queue.Len() > 0 {
		item := heap.Pop(queue).(int)
		v := item % n
		if item/n > distance[v] {
			continue
		}
		for _, a := range adjacent[v] {
			if d := distance[v] + a.weight; d < distance[a.to] {
				distance[a.to] = d
				heap.Push(queue, d*n+a.to)
			}
		}
	}

	answer := make([]bool, len(edges))
	if distance[n-1] == math.MaxInt {
		return answer
	}
	// Walk back from the target over tight edges only.
	seen := make([]bool, n)
	seen[n-1] = true
	stack := []int{n - 1}
	for len(stack) > 0 {
		v := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		for _, a := range adjacent[v] {
			if distance[a.to]+a.weight != distance[v] {
				continue
			}
			answer[a.id] = true
			if !seen[a.to] {
				seen[a.to] = true
				stack = append(stack, a.to)
			}
		}
	}
	return answer
}
