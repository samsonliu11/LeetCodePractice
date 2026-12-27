package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, shortestPath([][]int{{0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}}, 1), 6)
	equal(t, shortestPath([][]int{{0, 1, 1}, {1, 1, 1}, {1, 0, 0}}, 1), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 2000; round++ {
		rows, cols := r.between(1, 6), r.between(1, 6)
		grid := r.grid(rows, cols, 0, 0)
		for i := range grid {
			for j := range grid[i] {
				if r.Intn(10) < 6 {
					grid[i][j] = 1
				}
			}
		}
		grid[0][0], grid[rows-1][cols-1] = 0, 0
		k := r.between(1, 4)
		// used[i][j] is the least number of eliminations over walks of the current length.
		used := r.grid(rows, cols, 99, 99)
		used[0][0] = 0
		want := -1
		for steps := 0; steps <= rows*cols && want < 0; steps++ {
			if used[rows-1][cols-1] <= k {
				want = steps
			}
			next := r.grid(rows, cols, 99, 99)
			for i := range rows {
				for j := range cols {
					for _, d := range [][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
						if a, b := i+d[0], j+d[1]; a >= 0 && b >= 0 && a < rows && b < cols {
							next[i][j] = min(next[i][j], used[a][b]+grid[i][j])
						}
					}
				}
			}
			used = next
		}
		seen[want < 0]++
		equal(t, shortestPath(grid, k), want, grid, k)
	}
	ok(t, seen[true] > 50 && seen[false] > 50, seen)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	grid := r.grid(40, 40, 1, 1)
	grid[0][0], grid[39][39] = 0, 0
	equal(t, within(t, 200, func() int { return shortestPath(grid, 76) }), -1)
	equal(t, shortestPath(grid, 77), 78)
	equal(t, shortestPath([][]int{{0}}, 1), 0)
	within(t, 200, func() int { return shortestPath(r.grid(40, 40, 0, 1), 30) })
}
