package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, latestDayToCross(2, 2, [][]int{{1, 1}, {2, 1}, {1, 2}, {2, 2}}), 2)
	equal(t, latestDayToCross(2, 2, [][]int{{1, 1}, {1, 2}, {2, 1}, {2, 2}}), 1)
	equal(t, latestDayToCross(3, 3, [][]int{{1, 2}, {2, 1}, {3, 3}, {2, 2}, {1, 1}, {1, 3}, {2, 3}, {3, 2}, {3, 1}}), 3)
}

func crossable(row, col int, flooded [][]int) bool {
	seen := map[[2]int]bool{}
	for _, cell := range flooded {
		seen[[2]int{cell[0], cell[1]}] = true
	}
	var walk func(r, c int) bool
	walk = func(r, c int) bool {
		if r < 1 || c < 1 || c > col || seen[[2]int{r, c}] {
			return false
		}
		seen[[2]int{r, c}] = true
		return r == row || walk(r+1, c) || walk(r, c+1) || walk(r, c-1) || walk(r-1, c)
	}
	for c := 1; c <= col; c++ {
		if walk(1, c) {
			return true
		}
	}
	return false
}

func shuffledCells(r random, row, col int) [][]int {
	cells := make([][]int, row*col)
	for i, v := range r.Perm(row * col) {
		cells[i] = []int{v/col + 1, v%col + 1}
	}
	return cells
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		row, col := r.between(2, 6), r.between(2, 6)
		cells := shuffledCells(r, row, col)
		want := 0
		for crossable(row, col, cells[:want+1]) {
			want++
		}
		equal(t, latestDayToCross(row, col, cells), want, row, col, cells)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, size := range [][2]int{{2, 10000}, {10000, 2}, {141, 141}} {
		cells := shuffledCells(r, size[0], size[1])
		within(t, 500, func() int { return latestDayToCross(size[0], size[1], cells) })
	}
}
