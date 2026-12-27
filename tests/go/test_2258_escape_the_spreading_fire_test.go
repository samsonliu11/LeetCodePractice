package solution

import (
	"maps"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumMinutes([][]int{{0, 2, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 2, 1, 0}, {0, 2, 0, 0, 1, 2, 0}, {0, 0, 2, 2, 2, 0, 2}, {0, 0, 0, 0, 0, 0, 0}}), 3)
	equal(t, maximumMinutes([][]int{{0, 0, 0, 0}, {0, 1, 2, 0}, {0, 2, 0, 0}}), -1)
	equal(t, maximumMinutes([][]int{{0, 0, 0}, {2, 2, 0}, {1, 2, 0}}), 1000000000)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[int]int{}
	for round := 0; round < 2500; round++ {
		rows, cols := r.between(2, 6), r.between(2, 6)
		grid := r.grid(rows, cols, 0, 0)
		for range r.between(0, rows*cols/2) {
			grid[r.Intn(rows)][r.Intn(cols)] = 2
		}
		grid[0][0], grid[rows-1][cols-1] = 0, 0
		grow := func(cells map[[2]int]bool, stop map[[2]int]bool) map[[2]int]bool {
			next := maps.Clone(cells)
			for cell := range cells {
				for _, d := range [][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}} {
					a, b := cell[0]+d[0], cell[1]+d[1]
					if a >= 0 && b >= 0 && a < rows && b < cols && grid[a][b] != 2 && !stop[[2]int{a, b}] {
						next[[2]int{a, b}] = true
					}
				}
			}
			return next
		}
		// Many fires start as far from the safehouse as possible, which leaves time to wait.
		reached, last := map[[2]int]bool{}, [2]int{}
		for next := map[[2]int]bool{{rows - 1, cols - 1}: true}; len(next) > len(reached); next = grow(reached, nil) {
			for i := range rows * cols {
				if cell := [2]int{i / cols, i % cols}; next[cell] && !reached[cell] {
					last = cell
				}
			}
			reached = next
		}
		switch r.Intn(5) {
		case 0:
		case 1:
			grid[r.Intn(rows)][r.Intn(cols)] = 1
		default:
			grid[last[0]][last[1]] = 1
		}
		grid[0][0], grid[rows-1][cols-1] = 0, 0
		// Follow all positions the person can hold while the fire advances minute by minute.
		escapes := func(wait int) bool {
			fire := map[[2]int]bool{}
			for i := range rows {
				for j := range cols {
					if grid[i][j] == 1 {
						fire[[2]int{i, j}] = true
					}
				}
			}
			for range wait {
				fire = grow(fire, nil)
			}
			people := map[[2]int]bool{{0, 0}: true}
			if fire[[2]int{0, 0}] {
				return false
			}
			for range rows * cols {
				people = grow(people, fire)
				if people[[2]int{rows - 1, cols - 1}] {
					return true
				}
				fire = grow(fire, nil)
				for cell := range people {
					if fire[cell] {
						delete(people, cell)
					}
				}
			}
			return false
		}
		want := -1
		for want < rows*cols && escapes(want+1) {
			want++
		}
		if want == rows*cols {
			want = 1000000000
		}
		seen[min(want, 100)]++
		equal(t, maximumMinutes(grid), want, grid)
	}
	ok(t, min(seen[-1], seen[100]) > 100 && min(seen[0], seen[1], seen[2]) > 15, seen)
}

func TestLarge(t *testing.T) {
	grid := newRandom().grid(100, 200, 0, 0)
	equal(t, within(t, 50, func() int { return maximumMinutes(grid) }), 1000000000)
	grid[0][199] = 1
	equal(t, maximumMinutes(grid), -1)
}
