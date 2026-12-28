package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, canPartitionGrid([][]int{{1, 4}, {2, 3}}), true)
	equal(t, canPartitionGrid([][]int{{1, 2}, {3, 4}}), true)
	equal(t, canPartitionGrid([][]int{{1, 2, 4}, {2, 3, 5}}), false)
	equal(t, canPartitionGrid([][]int{{4, 1, 8}, {3, 2, 6}}), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 4000 {
		m, n := r.between(1, 4), r.between(1, 4)
		if m*n == 1 {
			continue
		}
		grid := r.grid(m, n, 1, r.pick(3, 9, 20))
		// connected tells whether the cells of a rectangle without one stay connected.
		connected := func(top, left, bottom, right, x, y int) bool {
			open := map[[2]int]bool{}
			for i := top; i < bottom; i++ {
				for j := left; j < right; j++ {
					if i != x || j != y {
						open[[2]int{i, j}] = true
					}
				}
			}
			var visit func(cell [2]int)
			visit = func(cell [2]int) {
				if open[cell] {
					delete(open, cell)
					visit([2]int{cell[0] + 1, cell[1]})
					visit([2]int{cell[0] - 1, cell[1]})
					visit([2]int{cell[0], cell[1] + 1})
					visit([2]int{cell[0], cell[1] - 1})
				}
			}
			for cell := range open {
				visit(cell)
				break
			}
			return len(open) == 0
		}
		sum := func(part [4]int) int {
			total := 0
			for i := part[0]; i < part[2]; i++ {
				for j := part[1]; j < part[3]; j++ {
					total += grid[i][j]
				}
			}
			return total
		}
		want := false
		try := func(a, b [4]int) {
			want = want || sum(a) == sum(b)
			for range 2 {
				for i := a[0]; i < a[2]; i++ {
					for j := a[1]; j < a[3]; j++ {
						want = want || sum(a)-grid[i][j] == sum(b) && connected(a[0], a[1], a[2], a[3], i, j)
					}
				}
				a, b = b, a
			}
		}
		for i := 1; i < m; i++ {
			try([4]int{0, 0, i, n}, [4]int{i, 0, m, n})
		}
		for j := 1; j < n; j++ {
			try([4]int{0, 0, m, j}, [4]int{0, j, m, n})
		}
		equal(t, canPartitionGrid(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	row := make([]int, n)
	for i := range row {
		row[i] = 1
	}
	equal(t, within(t, 60, func() bool { return canPartitionGrid([][]int{row}) }), true)
	column := make([][]int, n)
	for i := range column {
		column[i] = []int{2}
	}
	column[n/2][0] = 100000
	equal(t, within(t, 60, func() bool { return canPartitionGrid(column) }), false)
	equal(t, canPartitionGrid([][]int{{1}, {100000}}), false)
}
