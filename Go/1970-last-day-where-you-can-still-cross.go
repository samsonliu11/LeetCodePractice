// Time: O(rc * log(rc))
// Space: O(rc)
// Topic: Union-Find, Matrix

func latestDayToCross(row int, col int, cells [][]int) int {
	top, bottom := row*col, row*col+1
	parent := make([]int, row*col+2)
	for v := range parent {
		parent[v] = v
	}
	find := func(v int) int {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	land := make([]bool, row*col)
	// Undo the flooding from the last day until the land joins both sides.
	for day := len(cells) - 1; day >= 0; day-- {
		r, c := cells[day][0]-1, cells[day][1]-1
		v := r*col + c
		land[v] = true
		if r == 0 {
			parent[find(v)] = find(top)
		}
		if r == row-1 {
			parent[find(v)] = find(bottom)
		}
		if r > 0 && land[v-col] {
			parent[find(v)] = find(v - col)
		}
		if r < row-1 && land[v+col] {
			parent[find(v)] = find(v + col)
		}
		if c > 0 && land[v-1] {
			parent[find(v)] = find(v - 1)
		}
		if c < col-1 && land[v+1] {
			parent[find(v)] = find(v + 1)
		}
		if find(top) == find(bottom) {
			return day
		}
	}
	return 0
}
