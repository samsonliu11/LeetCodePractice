// Time: O(l + q) expected
// Space: O(l)
// Topic: Hash Table, Matrix, Simulation

func gridIllumination(n int, lamps [][]int, queries [][]int) []int {
	type cell struct{ row, col int }
	on := make(map[cell]bool, len(lamps))
	rows, cols := make(map[int]int), make(map[int]int)
	falling, rising := make(map[int]int), make(map[int]int)
	change := func(at cell, by int) {
		rows[at.row] += by
		cols[at.col] += by
		falling[at.row-at.col] += by
		rising[at.row+at.col] += by
	}
	for _, lamp := range lamps {
		at := cell{lamp[0], lamp[1]}
		if !on[at] {
			on[at] = true
			change(at, 1)
		}
	}
	answer := make([]int, len(queries))
	for i, q := range queries {
		r, c := q[0], q[1]
		if rows[r] > 0 || cols[c] > 0 || falling[r-c] > 0 || rising[r+c] > 0 {
			answer[i] = 1
		}
		for y := r - 1; y <= r+1; y++ {
			for x := c - 1; x <= c+1; x++ {
				if at := (cell{y, x}); on[at] {
					delete(on, at)
					change(at, -1)
				}
			}
		}
	}
	return answer
}
