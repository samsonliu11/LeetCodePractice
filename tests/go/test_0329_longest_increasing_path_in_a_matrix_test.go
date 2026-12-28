package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, longestIncreasingPath([][]int{{9, 9, 4}, {6, 6, 8}, {2, 1, 1}}), 4)
	equal(t, longestIncreasingPath([][]int{{3, 4, 5}, {3, 2, 6}, {2, 2, 1}}), 4)
	equal(t, longestIncreasingPath([][]int{{1}}), 1)
}

func walk(matrix [][]int, r, c int) int {
	best := 0
	for y := range matrix {
		for x := range matrix[y] {
			if (y-r)*(y-r)+(x-c)*(x-c) == 1 && matrix[y][x] > matrix[r][c] {
				best = max(best, walk(matrix, y, x))
			}
		}
	}
	return best + 1
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		matrix := r.grid(r.between(1, 5), r.between(1, 5), 0, r.pick(1, 6, 2147483647))
		want := 0
		for y := range matrix {
			for x := range matrix[y] {
				want = max(want, walk(matrix, y, x))
			}
		}
		equal(t, longestIncreasingPath(matrix), want, matrix)
	}
}

func TestLarge(t *testing.T) {
	snake, flat := make([][]int, 200), make([][]int, 200)
	for i := range snake {
		snake[i], flat[i] = make([]int, 200), make([]int, 200)
		for j := range snake[i] {
			snake[i][j] = 200*i + j
			if i%2 == 1 {
				snake[i][j] = 200*i + 199 - j
			}
		}
	}
	equal(t, within(t, 100, func() int { return longestIncreasingPath(snake) }), 40000)
	equal(t, longestIncreasingPath(flat), 1)
}
