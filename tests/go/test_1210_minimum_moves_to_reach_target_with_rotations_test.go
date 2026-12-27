package solution

import (
	"maps"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumMoves([][]int{{0, 0, 0, 0, 0, 1}, {1, 1, 0, 0, 1, 0}, {0, 0, 0, 0, 1, 1}, {0, 0, 1, 0, 1, 0}, {0, 1, 1, 0, 0, 0}, {0, 1, 1, 0, 0, 0}}), 11)
	equal(t, minimumMoves([][]int{{0, 0, 1, 1, 1, 1}, {0, 0, 0, 0, 1, 1}, {1, 1, 0, 0, 0, 1}, {1, 1, 1, 0, 0, 1}, {1, 1, 1, 0, 0, 1}, {1, 1, 1, 0, 0, 0}}), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 2000; round++ {
		n := r.between(2, 6)
		grid := r.grid(n, n, 0, 0)
		for i := range n {
			for j := range n {
				if i+j > 1 && r.Intn(5) == 0 {
					grid[i][j] = 1
				}
			}
		}
		grid[0][0], grid[0][1] = 0, 0
		// Snakes are pairs of cells (tail, head); relax the costs of all moves until stable.
		free := func(cells ...int) bool {
			for _, cell := range cells {
				if cell%10 >= n || cell/10 >= n || grid[cell/10][cell%10] == 1 {
					return false
				}
			}
			return true
		}
		cost := map[[2]int]int{{0, 1}: 0}
		for changed := true; changed; {
			changed = false
			for snake, steps := range maps.Clone(cost) {
				a, b := snake[0], snake[1]
				options := [][2]int{{a + 1, b + 1}, {a + 10, b + 10}}
				if b == a+1 && free(a+10, a+11) {
					options = append(options, [2]int{a, a + 10})
				}
				if b == a+10 && free(a+1, a+11) {
					options = append(options, [2]int{a, a + 1})
				}
				for _, next := range options {
					if old, known := cost[next]; free(next[0], next[1]) && (!known || steps+1 < old) {
						cost[next] = steps + 1
						changed = true
					}
				}
			}
		}
		want, reached := cost[[2]int{(n-1)*10 + n - 2, (n-1)*10 + n - 1}]
		if !reached {
			want = -1
		}
		seen[reached]++
		equal(t, minimumMoves(grid), want, grid)
	}
	ok(t, seen[true] > 100 && seen[false] > 100, seen)
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 100, func() int { return minimumMoves(newRandom().grid(100, 100, 0, 0)) }), 197)
}
