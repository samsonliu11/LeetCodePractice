package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, matrixRankTransform([][]int{{1, 2}, {3, 4}}), [][]int{{1, 2}, {2, 3}})
	equal(t, matrixRankTransform([][]int{{7, 7}, {7, 7}}), [][]int{{1, 1}, {1, 1}})
	equal(t, matrixRankTransform([][]int{{20, -21, 14}, {-19, 4, 19}, {22, -47, 24}, {-19, 4, 19}}), [][]int{{4, 2, 3}, {1, 3, 4}, {5, 1, 6}, {1, 3, 4}})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		rows, cols := r.between(1, 6), r.between(1, 6)
		top := r.pick(2, 6, 1000000000)
		matrix, want := r.grid(rows, cols, -top, top), r.grid(rows, cols, 1, 1)
		// Raise ranks from 1 until all rules hold; this yields the least solution.
		for changed := true; changed; {
			changed = false
			for a := range rows * cols {
				for b := range rows * cols {
					i, j, x, y := a/cols, a%cols, b/cols, b%cols
					if i != x && j != y {
						continue
					}
					needed := want[x][y]
					if matrix[x][y] < matrix[i][j] {
						needed++
					}
					if matrix[x][y] <= matrix[i][j] && want[i][j] < needed {
						want[i][j] = needed
						changed = true
					}
				}
			}
		}
		kept := clone2(matrix)
		equal(t, matrixRankTransform(matrix), want, matrix)
		equal(t, matrix, kept)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	matrix := make([][]int, 500)
	for i := range matrix {
		for j := range 500 {
			matrix[i] = append(matrix[i], i+j)
		}
	}
	got := within(t, 500, func() [][]int { return matrixRankTransform(matrix) })
	equal(t, got[499][499], 999)
	equal(t, got[123][321], 445)
	got = within(t, 500, func() [][]int { return matrixRankTransform(r.grid(500, 500, 7, 7)) })
	equal(t, got[499][0], 1)
	within(t, 500, func() [][]int { return matrixRankTransform(r.grid(500, 500, -1000000000, 1000000000)) })
}
