package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, totalNQueens(4), 2)
	equal(t, totalNQueens(1), 1)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 8; n++ {
		want, columns := 0, make([]int, n)
		for i := range columns {
			columns[i] = i
		}
		permute(columns, func(p []int) {
			for a := range p {
				for b := range a {
					if d := p[a] - p[b]; d == a-b || d == b-a {
						return
					}
				}
			}
			want++
		})
		equal(t, totalNQueens(n), want, n)
	}
	equal(t, totalNQueens(9), 352)
}
