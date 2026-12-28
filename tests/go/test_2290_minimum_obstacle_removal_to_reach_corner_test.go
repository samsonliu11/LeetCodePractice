package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumObstacles([][]int{{0, 1, 1}, {1, 1, 0}, {1, 1, 0}}), 2)
	equal(t, minimumObstacles([][]int{{0, 1, 0, 0, 0}, {0, 1, 0, 1, 0}, {0, 0, 0, 1, 0}}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		m, n := r.between(1, 6), r.between(2, 6)
		grid := r.grid(m, n, 0, 1)
		grid[0][0], grid[m-1][n-1] = 0, 0
		// Bellman-Ford relaxation until nothing improves.
		cost := make([]int, m*n)
		for i := range cost {
			cost[i] = m * n
		}
		cost[0] = 0
		for changed := true; changed; {
			changed = false
			for a := range cost {
				for b := range cost {
					if max(a/n-b/n, b/n-a/n)+max(a%n-b%n, b%n-a%n) == 1 && cost[a]+grid[b/n][b%n] < cost[b] {
						cost[b], changed = cost[a]+grid[b/n][b%n], true
					}
				}
			}
		}
		equal(t, minimumObstacles(grid), cost[m*n-1], grid)
	}
}

func TestLarge(t *testing.T) {
	row := [][]int{make([]int, 100000)}
	for i := 1; i < 99999; i++ {
		row[0][i] = 1
	}
	equal(t, within(t, 100, func() int { return minimumObstacles(row) }), 99998)
	square := make([][]int, 315)
	for i := range square {
		square[i] = make([]int, 317)
		for j := range square[i] {
			// Alternating walls leave one gap at opposite ends.
			if i%2 == 1 && j != i/2%2*316 {
				square[i][j] = 1
			}
		}
	}
	equal(t, within(t, 100, func() int { return minimumObstacles(square) }), 0)
}
