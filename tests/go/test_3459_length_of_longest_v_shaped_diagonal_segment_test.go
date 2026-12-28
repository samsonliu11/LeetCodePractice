package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, lenOfVDiagonal([][]int{{2, 2, 1, 2, 2}, {2, 0, 2, 2, 0}, {2, 0, 1, 1, 0}, {1, 0, 2, 2, 2}, {2, 0, 0, 2, 2}}), 5)
	equal(t, lenOfVDiagonal([][]int{{2, 2, 2, 2, 2}, {2, 0, 2, 2, 0}, {2, 0, 1, 1, 0}, {1, 0, 2, 2, 2}, {2, 0, 0, 2, 2}}), 4)
	equal(t, lenOfVDiagonal([][]int{{1, 2, 2, 2, 2}, {2, 2, 2, 2, 0}, {2, 0, 0, 0, 0}, {0, 0, 2, 2, 2}, {2, 0, 0, 2, 0}}), 5)
	equal(t, lenOfVDiagonal([][]int{{1}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	directions := [][]int{{1, 1}, {1, -1}, {-1, -1}, {-1, 1}}
	for range 3000 {
		n, m := r.between(1, 7), r.between(1, 7)
		grid := r.grid(n, m, 0, 2)
		if r.Intn(2) == 0 {
			// Alternating rows make long segments likely.
			for i := range grid {
				for j := range grid[i] {
					if r.Intn(8) > 0 {
						grid[i][j] = i % 2 * 2
					}
				}
			}
		}
		want := 0
		var walk func(y, x, d, length int, turned bool)
		walk = func(y, x, d, length int, turned bool) {
			expected := 1
			if length > 0 {
				expected = length % 2 * 2
			}
			if y < 0 || y >= n || x < 0 || x >= m || grid[y][x] != expected {
				return
			}
			want = max(want, length+1)
			walk(y+directions[d][0], x+directions[d][1], d, length+1, turned)
			if !turned {
				d = (d + 1) % 4
				walk(y+directions[d][0], x+directions[d][1], d, length+1, true)
			}
		}
		for y := range n {
			for x := range m {
				for d := range 4 {
					walk(y, x, d, 0, false)
				}
			}
		}
		equal(t, lenOfVDiagonal(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	grid := make([][]int, 500)
	for i := range grid {
		grid[i] = make([]int, 500)
		for j := range grid[i] {
			grid[i][j] = i % 2 * 2
		}
	}
	grid[0][0] = 1
	equal(t, within(t, 150, func() int { return lenOfVDiagonal(grid) }), 500)
	grid[0][0], grid[0][250] = 0, 1
	equal(t, within(t, 150, func() int { return lenOfVDiagonal(grid) }), 500)
	equal(t, lenOfVDiagonal([][]int{{0, 2}}), 0)
}
