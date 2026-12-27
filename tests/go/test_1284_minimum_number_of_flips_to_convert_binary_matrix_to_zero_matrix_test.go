package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minFlips([][]int{{0, 0}, {0, 1}}), 3)
	equal(t, minFlips([][]int{{0}}), 0)
	equal(t, minFlips([][]int{{1, 0, 0}, {1, 0, 0}}), -1)
}

func TestExhaustive(t *testing.T) {
	for rows := 1; rows <= 3; rows++ {
		for cols := 1; cols <= 3; cols++ {
			// Breadth-first search from the zero matrix reaches every solvable one.
			start := strings.Repeat("0", rows*cols)
			steps, queue := map[string]int{start: 0}, []string{start}
			for len(queue) > 0 {
				s := queue[0]
				queue = queue[1:]
				for cell := range rows * cols {
					next := []byte(s)
					r, c := cell/cols, cell%cols
					for _, d := range [][2]int{{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
						if x, y := r+d[0], c+d[1]; x >= 0 && x < rows && y >= 0 && y < cols {
							next[x*cols+y] ^= 1
						}
					}
					if _, seen := steps[string(next)]; !seen {
						steps[string(next)] = steps[s] + 1
						queue = append(queue, string(next))
					}
				}
			}
			for mask := range 1 << (rows * cols) {
				mat, key := make([][]int, rows), ""
				for r := range mat {
					for c := range cols {
						bit := mask >> (r*cols + c) & 1
						mat[r] = append(mat[r], bit)
						key += strconv.Itoa(bit)
					}
				}
				want, solvable := steps[key]
				if !solvable {
					want = -1
				}
				equal(t, minFlips(mat), want, mat)
			}
		}
	}
}
