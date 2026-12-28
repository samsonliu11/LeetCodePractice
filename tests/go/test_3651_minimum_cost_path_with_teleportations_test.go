package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minCost([][]int{{1, 3, 3}, {2, 5, 4}, {4, 3, 5}}, 2), 7)
	equal(t, minCost([][]int{{1, 2}, {2, 3}, {3, 4}}, 1), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m, n, k := r.between(2, 4), r.between(2, 4), r.between(0, 3)
		grid := r.grid(m, n, 0, r.pick(2, 9, 10000))
		// Bellman-Ford over (cell, teleports used).
		cost := make([][]int, k+1)
		for j := range cost {
			cost[j] = make([]int, m*n)
			for i := range cost[j] {
				cost[j][i] = 1 << 40
			}
		}
		cost[0][0] = 0
		for changed := true; changed; {
			changed = false
			for j := range cost {
				for a := range m * n {
					for b := range m * n {
						if a+1 == b && b%n > 0 || a+n == b {
							if c := cost[j][a] + grid[b/n][b%n]; c < cost[j][b] {
								cost[j][b], changed = c, true
							}
						}
						if j < k && grid[b/n][b%n] <= grid[a/n][a%n] && cost[j][a] < cost[j+1][b] {
							cost[j+1][b], changed = cost[j][a], true
						}
					}
				}
			}
		}
		want := 1 << 40
		for j := range cost {
			want = min(want, cost[j][m*n-1])
		}
		equal(t, minCost(grid, k), want, grid, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	grid := r.grid(80, 80, 0, 10000)
	within(t, 100, func() int { return minCost(grid, 10) })
	for i := range grid {
		for j := range grid[i] {
			grid[i][j] = 10000
		}
	}
	equal(t, minCost(grid, 0), 1580000)
	equal(t, within(t, 100, func() int { return minCost(grid, 10) }), 0)
	grid[0][0] = 0
	equal(t, minCost(grid, 1), 10000)
}
