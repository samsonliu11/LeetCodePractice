package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countPaths([][]int{{1, 1}, {3, 4}}), 8)
	equal(t, countPaths([][]int{{1}, {2}}), 3)
}

func walks(grid [][]int, r, c int) int {
	count := 1
	for y := range grid {
		for x := range grid[y] {
			if (y-r)*(y-r)+(x-c)*(x-c) == 1 && grid[y][x] > grid[r][c] {
				count += walks(grid, y, x)
			}
		}
	}
	return count
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		grid := r.grid(r.between(1, 5), r.between(1, 5), 1, r.pick(2, 6, 100000))
		want := 0
		for y := range grid {
			for x := range grid[y] {
				want += walks(grid, y, x)
			}
		}
		equal(t, countPaths(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	row := [][]int{make([]int, 1000)}
	for i := range row[0] {
		row[0][i] = i + 1
	}
	equal(t, countPaths(row), 500500)
	// Paths between diagonal cells are binomial coefficients: the total is C(2n+2, n+1) - (n+1)^2 - ... mod p.
	n := 316
	square := make([][]int, n)
	for i := range square {
		square[i] = make([]int, n)
		for j := range square[i] {
			square[i][j] = i + j + 1
		}
	}
	const mod = 1000000007
	want := 0
	ways := make([][]int, n)
	for i := range ways {
		ways[i] = make([]int, n)
		for j := range ways[i] {
			ways[i][j] = 1
			if i > 0 && j > 0 {
				ways[i][j] = (ways[i-1][j] + ways[i][j-1]) % mod
			}
			// Offset (i, j) fits in the square this many times.
			want = (want + (n-i)*(n-j)*ways[i][j]) % mod
		}
	}
	equal(t, within(t, 100, func() int { return countPaths(square) }), want)
}
