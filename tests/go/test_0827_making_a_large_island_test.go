package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, largestIsland([][]int{{1, 0}, {0, 1}}), 3)
	equal(t, largestIsland([][]int{{1, 1}, {1, 0}}), 4)
	equal(t, largestIsland([][]int{{1, 1}, {1, 1}}), 4)
}

func island(grid [][]int, r, c int) int {
	if r < 0 || c < 0 || r == len(grid) || c == len(grid) || grid[r][c] != 1 {
		return 0
	}
	grid[r][c] = 2
	return 1 + island(grid, r+1, c) + island(grid, r-1, c) + island(grid, r, c+1) + island(grid, r, c-1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 6)
		grid, want := r.grid(n, n, 0, 1), 0
		for cell := range n * n {
			trial := clone2(grid)
			trial[cell/n][cell%n] = 1
			for i := range n * n {
				want = max(want, island(trial, i/n, i%n))
			}
		}
		equal(t, largestIsland(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 100, func() int { return largestIsland(r.grid(500, 500, 1, 1)) }), 250000)
	equal(t, within(t, 100, func() int { return largestIsland(r.grid(500, 500, 0, 0)) }), 1)
	grid := r.grid(500, 500, 1, 1)
	for i := range 500 {
		grid[250][i] = 0
	}
	equal(t, within(t, 100, func() int { return largestIsland(grid) }), 249501)
}
