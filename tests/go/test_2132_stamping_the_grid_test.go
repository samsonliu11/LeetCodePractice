package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, possibleToStamp([][]int{{1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}}, 4, 3), true)
	equal(t, possibleToStamp([][]int{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}, 2, 2), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 4000; round++ {
		rows, cols := r.between(1, 6), r.between(1, 6)
		grid := r.grid(rows, cols, 0, 0)
		for range r.between(0, 5) {
			grid[r.Intn(rows)][r.Intn(cols)] = 1
		}
		h, w := r.between(1, 3), r.between(1, 3)
		covered := clone2(grid)
		for i := 0; i+h <= rows; i++ {
			for j := 0; j+w <= cols; j++ {
				free := true
				for cell := range h * w {
					free = free && grid[i+cell/w][j+cell%w] == 0
				}
				for cell := range h * w {
					if free {
						covered[i+cell/w][j+cell%w] = 1
					}
				}
			}
		}
		want := true
		for _, row := range covered {
			want = want && !slices.Contains(row, 0)
		}
		seen[want]++
		equal(t, possibleToStamp(grid, h, w), want, grid, h, w)
	}
	ok(t, seen[true] > 300 && seen[false] > 300, seen)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 300, func() bool { return possibleToStamp(r.grid(2, 100000, 0, 0), 2, 100000) }), true)
	equal(t, within(t, 300, func() bool { return possibleToStamp(r.grid(100000, 2, 0, 0), 100000, 3) }), false)
	equal(t, possibleToStamp(r.grid(1, 5, 1, 1), 100000, 100000), true)
}
