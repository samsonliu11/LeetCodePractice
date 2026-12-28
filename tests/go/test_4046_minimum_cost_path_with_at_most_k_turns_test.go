package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCost([][]int{{2, 7, 3}, {1, 4, 5}}, 1), 12)
	equal(t, minCost([][]int{{4, 1, 9}, {3, 2, 5}, {4, 8, 6}}, 2), 20)
	equal(t, minCost([][]int{{1, 9}, {3, 4}}, 0), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m, n := r.between(1, 5), r.between(1, 5)
		grid, k := r.grid(m, n, 0, r.pick(1, 9, 1000)), r.Intn(min(m, n))
		// Bellman-Ford over (cell, last direction, turns).
		const none = 1 << 40
		cost := make([]int, m*n*4*(k+1))
		for i := range cost {
			cost[i] = none
		}
		for d := range 4 {
			cost[d*(k+1)] = grid[0][0]
		}
		for changed := true; changed; {
			changed = false
			for s, c := range cost {
				turns, from, at := s%(k+1), s/(k+1)%4, s/(k+1)/4
				for d, move := range [][]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
					y, x, used := at/n+move[0], at%n+move[1], turns
					if d != from {
						used++
					}
					if c == none || used > k || y < 0 || y >= m || x < 0 || x >= n {
						continue
					}
					to := ((y*n+x)*4+d)*(k+1) + used
					if c+grid[y][x] < cost[to] {
						cost[to], changed = c+grid[y][x], true
					}
				}
			}
		}
		want := slices.Min(cost[(m*n-1)*4*(k+1):])
		if want == none {
			want = -1
		}
		equal(t, minCost(grid, k), want, grid, k)
	}
}

func TestLarge(t *testing.T) {
	grid := make([][]int, 75)
	for i := range grid {
		grid[i] = make([]int, 75)
		for j := range grid[i] {
			grid[i][j] = 1000
		}
	}
	equal(t, within(t, 150, func() int { return minCost(grid, 74) }), 149000)
	equal(t, minCost(grid, 0), -1)
	equal(t, minCost(grid[:1], 0), 75000)
	equal(t, minCost([][]int{{7}}, 0), 7)
}
