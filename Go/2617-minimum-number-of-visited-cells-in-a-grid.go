// Time: O(mn log(mn))
// Space: O(mn)
// Topic: Matrix, Dynamic Programming, Monotonic Stack, Binary Search

import "sort"

func minimumVisitedCells(grid [][]int) int {
	const none = 1 << 30
	type entry struct{ at, cost int }
	m, n := len(grid), len(grid[0])
	// Going backwards, each row and column keeps only the later cells that no nearer one beats.
	columns := make([][]entry, n)
	query := func(stack []entry, limit int) int {
		// The farthest cell within the limit is the cheapest one.
		i := sort.Search(len(stack), func(i int) bool { return stack[i].at <= limit })
		if i == len(stack) {
			return none
		}
		return stack[i].cost
	}
	push := func(stack []entry, e entry) []entry {
		for len(stack) > 0 && stack[len(stack)-1].cost >= e.cost {
			stack = stack[:len(stack)-1]
		}
		return append(stack, e)
	}
	cost := none
	var row []entry
	for i := m - 1; i >= 0; i-- {
		row = row[:0]
		for j := n - 1; j >= 0; j-- {
			cost = none
			if i == m-1 && j == n-1 {
				cost = 1
			} else if reach := grid[i][j]; reach > 0 {
				cost = min(query(row, j+reach), query(columns[j], i+reach)) + 1
			}
			if cost < none {
				row = push(row, entry{j, cost})
				columns[j] = push(columns[j], entry{i, cost})
			}
		}
	}
	if cost >= none {
		return -1
	}
	return cost
}
