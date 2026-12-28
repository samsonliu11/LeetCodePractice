// Time: O(mn log(mn))
// Space: O(mn)
// Topic: Matrix, Graph, Shortest Path, Heap

import "math"

func minCost(m int, n int, penalty [][]int) int64 {
	// A state is a cell and whether the next action has an even number.
	best := make([]int, 2*m*n)
	for i := range best {
		best[i] = math.MaxInt
	}
	best[0] = 1
	// Costs stay below 2^36 and states below 2^18, so one integer orders the queue.
	const stateBits = 18
	queue := &costs{1 << stateBits}
	for {
		top := queue.pop()
		cost, state := top>>stateBits, top&(1<<stateBits-1)
		if cost > best[state] {
			continue
		}
		cell, even := state/2, state%2
		i, j := cell/n, cell%n
		if cell == m*n-1 {
			return int64(cost)
		}
		fine := penalty[i][j]
		visit := func(cell, cost int) {
			if next := 2*cell + 1 - even; cost < best[next] {
				best[next] = cost
				queue.push(cost<<stateBits | next)
			}
		}
		visit(cell, cost+fine)
		// Right and down follow the rule on odd actions, left and up on even ones.
		forward, backward := cost+even*fine, cost+(1-even)*fine
		if j+1 < n {
			visit(cell+1, forward+(i+1)*(j+2))
		}
		if i+1 < m {
			visit(cell+n, forward+(i+2)*(j+1))
		}
		if j > 0 {
			visit(cell-1, backward+(i+1)*j)
		}
		if i > 0 {
			visit(cell-n, backward+i*(j+1))
		}
	}
}

// costs is a binary heap with the smallest number on top.
type costs []int

func (h *costs) push(x int) {
	*h = append(*h, x)
	row := *h
	i := len(row) - 1
	for i > 0 && row[(i-1)/2] > x {
		row[i] = row[(i-1)/2]
		i = (i - 1) / 2
	}
	row[i] = x
}

func (h *costs) pop() int {
	row := *h
	top, x := row[0], row[len(row)-1]
	row = row[:len(row)-1]
	*h = row
	i := 0
	for 2*i+1 < len(row) {
		child := 2*i + 1
		if child+1 < len(row) && row[child+1] < row[child] {
			child++
		}
		if row[child] >= x {
			break
		}
		row[i] = row[child]
		i = child
	}
	if len(row) > 0 {
		row[i] = x
	}
	return top
}
