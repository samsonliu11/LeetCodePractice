package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, uniquePathsIII([][]int{{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 2, -1}}), 2)
	equal(t, uniquePathsIII([][]int{{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 2}}), 4)
	equal(t, uniquePathsIII([][]int{{0, 1}, {2, 0}}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		m := r.between(1, 3)
		n := r.between(2, 9/m)
		grid := r.grid(m, n, -3, 0)
		var inner []int
		order := r.Perm(m * n)
		for i := range m * n {
			if grid[i/n][i%n] > -3 {
				grid[i/n][i%n] = 0
			} else {
				grid[i/n][i%n] = -1
			}
		}
		from, to := order[0], order[1]
		grid[from/n][from%n], grid[to/n][to%n] = 1, 2
		for i := range m * n {
			if grid[i/n][i%n] == 0 {
				inner = append(inner, i)
			}
		}
		// Try every order of the empty squares.
		want := 0
		permute(inner, func(items []int) {
			at := from
			for _, next := range append(slices.Clone(items), to) {
				if max(at/n-next/n, next/n-at/n)+max(at%n-next%n, next%n-at%n) != 1 {
					return
				}
				at = next
			}
			want++
		})
		equal(t, uniquePathsIII(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	grid := make([][]int, 4)
	for i := range grid {
		grid[i] = make([]int, 5)
	}
	grid[0][0], grid[3][4] = 1, 2
	equal(t, within(t, 200, func() int { return uniquePathsIII(grid) }), 20)
	equal(t, uniquePathsIII([][]int{{1, 2}}), 1)
	equal(t, uniquePathsIII([][]int{{1, 2, 0}}), 0)
}
