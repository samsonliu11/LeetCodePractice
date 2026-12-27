package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minFallingPathSum([][]int{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}), 13)
	equal(t, minFallingPathSum([][]int{{7}}), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 5)
		grid, want := r.grid(n, n, -r.pick(2, 99), 9), 1<<30
		var fall func(row, last, sum int)
		fall = func(row, last, sum int) {
			if row == n {
				want = min(want, sum)
				return
			}
			for c, x := range grid[row] {
				if c != last {
					fall(row+1, c, sum+x)
				}
			}
		}
		fall(0, -1, 0)
		equal(t, minFallingPathSum(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	grid := newRandom().grid(200, 200, 99, 99)
	for _, row := range grid {
		row[7] = -99
	}
	equal(t, minFallingPathSum(grid), 0)
}
