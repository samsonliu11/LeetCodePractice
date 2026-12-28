package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumVisitedCells([][]int{{3, 4, 2, 1}, {4, 2, 3, 1}, {2, 1, 0, 0}, {2, 4, 0, 0}}), 4)
	equal(t, minimumVisitedCells([][]int{{3, 4, 2, 1}, {4, 2, 1, 1}, {2, 1, 1, 0}, {3, 4, 1, 0}}), 3)
	equal(t, minimumVisitedCells([][]int{{2, 1, 0}, {1, 0, 0}}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		m, n := r.between(1, 6), r.between(1, 6)
		grid := r.grid(m, n, 0, min(m*n-1, r.between(1, 5)))
		grid[m-1][n-1] = 0
		// Cells only move right or down, so a backward scan settles every cell.
		cost := make([][]int, m)
		for i := m - 1; i >= 0; i-- {
			cost[i] = make([]int, n)
			for j := n - 1; j >= 0; j-- {
				cost[i][j] = 1000
				if i == m-1 && j == n-1 {
					cost[i][j] = 1
				}
				for s := 1; s <= grid[i][j]; s++ {
					if j+s < n {
						cost[i][j] = min(cost[i][j], cost[i][j+s]+1)
					}
					if i+s < m {
						cost[i][j] = min(cost[i][j], cost[i+s][j]+1)
					}
				}
			}
		}
		want := cost[0][0]
		if want >= 1000 {
			want = -1
		}
		equal(t, minimumVisitedCells(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	fill := func(m, n, value int) [][]int {
		grid := make([][]int, m)
		for i := range grid {
			grid[i] = make([]int, n)
			for j := range grid[i] {
				grid[i][j] = value
			}
		}
		grid[m-1][n-1] = 0
		return grid
	}
	equal(t, within(t, 100, func() int { return minimumVisitedCells(fill(1, 100000, 1)) }), 100000)
	equal(t, within(t, 100, func() int { return minimumVisitedCells(fill(100000, 1, 99999)) }), 2)
	equal(t, within(t, 100, func() int { return minimumVisitedCells(fill(316, 316, 99855)) }), 3)
	equal(t, within(t, 100, func() int { return minimumVisitedCells(fill(316, 316, 1)) }), 631)
	equal(t, minimumVisitedCells([][]int{{0}}), 1)
}
