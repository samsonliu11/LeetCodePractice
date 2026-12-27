package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxIncreasingCells([][]int{{3, 1}, {3, 4}}), 2)
	equal(t, maxIncreasingCells([][]int{{1, 1}, {1, 1}}), 1)
	equal(t, maxIncreasingCells([][]int{{3, 1, 6}, {-9, 5, 7}}), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		rows, cols, top := r.between(1, 5), r.between(1, 5), r.pick(1, 4, 100000)
		mat, want := r.grid(rows, cols, -top, top), 0
		memo := map[int]int{}
		var visit func(i, j int) int
		visit = func(i, j int) int {
			if known := memo[i*9+j]; known > 0 {
				return known
			}
			best := 0
			for x := range rows {
				for y := range cols {
					if (x == i || y == j) && mat[x][y] > mat[i][j] {
						best = max(best, visit(x, y))
					}
				}
			}
			memo[i*9+j] = best + 1
			return best + 1
		}
		for i := range rows {
			for j := range cols {
				want = max(want, visit(i, j))
			}
		}
		equal(t, maxIncreasingCells(mat), want, mat)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	row := make([]int, 100000)
	for i := range row {
		row[i] = 100000 - 2*i
	}
	equal(t, within(t, 300, func() int { return maxIncreasingCells([][]int{row}) }), 100000)
	equal(t, within(t, 300, func() int { return maxIncreasingCells(r.grid(100000, 1, 5, 5)) }), 1)
	within(t, 300, func() int { return maxIncreasingCells(r.grid(316, 316, -100000, 100000)) })
}
