package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumTime([][]int{{0, 1, 3, 2}, {5, 1, 2, 5}, {4, 3, 8, 6}}), 7)
	equal(t, minimumTime([][]int{{0, 2, 4}, {3, 2, 1}, {1, 0, 4}}), -1)
}

func simulate(grid [][]int) int {
	rows, cols := len(grid), len(grid[0])
	at := map[[2]int]bool{{0, 0}: true}
	for now := 0; now < 60; now++ {
		if at[[2]int{rows - 1, cols - 1}] {
			return now
		}
		next := map[[2]int]bool{}
		for p := range at {
			for _, q := range [][2]int{{p[0] + 1, p[1]}, {p[0] - 1, p[1]}, {p[0], p[1] + 1}, {p[0], p[1] - 1}} {
				if q[0] >= 0 && q[1] >= 0 && q[0] < rows && q[1] < cols && grid[q[0]][q[1]] <= now+1 {
					next[q] = true
				}
			}
		}
		at = next
	}
	return -1
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		grid := r.grid(r.between(2, 5), r.between(2, 5), 0, r.pick(2, 6, 20))
		grid[0][0] = 0
		equal(t, minimumTime(grid), simulate(grid), grid)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, size := range [][2]int{{316, 316}, {1000, 100}} {
		grid := r.grid(size[0], size[1], 0, 100000)
		grid[0][0], grid[0][1] = 0, 1
		within(t, 1000, func() int { return minimumTime(grid) })
	}
	flat := make([][]int, 100)
	for i := range flat {
		flat[i] = make([]int, 1000)
	}
	equal(t, within(t, 1000, func() int { return minimumTime(flat) }), 1098)
}
