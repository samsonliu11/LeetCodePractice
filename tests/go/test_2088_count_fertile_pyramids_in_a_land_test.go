package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countPyramids([][]int{{0, 1, 1, 0}, {1, 1, 1, 1}}), 2)
	equal(t, countPyramids([][]int{{1, 1, 1}, {1, 1, 1}}), 2)
	equal(t, countPyramids([][]int{{1, 1, 1, 1, 0}, {1, 1, 1, 1, 1}, {1, 1, 1, 1, 1}, {0, 1, 0, 0, 1}}), 13)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		rows, cols := r.between(1, 6), r.between(1, 9)
		grid, want := r.grid(rows, cols, 1, 1), 0
		for range r.between(0, 8) {
			grid[r.Intn(rows)][r.Intn(cols)] = 0
		}
		for i := range rows {
			for j := range cols {
				for _, side := range []int{1, -1} {
					for h := 2; h <= rows; h++ {
						valid := true
						for level := range h {
							for c := j - level; c <= j+level; c++ {
								x := i + side*level
								valid = valid && x >= 0 && x < rows && c >= 0 && c < cols && grid[x][c] == 1
							}
						}
						if valid {
							want++
						}
					}
				}
			}
		}
		equal(t, countPyramids(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 50, func() int { return countPyramids(r.grid(1000, 100, 1, 1)) }), 2*(2*(49*50/2)*950+2*tail()))
	equal(t, countPyramids(r.grid(1, 1000, 1, 1)), 0)
}

// tail sums min(column, remaining rows) over the lowest 50 rows and half of 100 columns.
func tail() int {
	sum := 0
	for rows := range 50 {
		for column := range 50 {
			sum += min(column, rows)
		}
	}
	return sum
}
