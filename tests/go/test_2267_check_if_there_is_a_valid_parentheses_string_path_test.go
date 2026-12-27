package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, hasValidPath(board("(((", ")()", "(()", "(()")), true)
	equal(t, hasValidPath(board("))", "((")), false)
}

func board(rows ...string) [][]byte {
	grid := make([][]byte, len(rows))
	for i, row := range rows {
		grid[i] = []byte(row)
	}
	return grid
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 4000; round++ {
		rows, cols := make([]string, r.between(1, 6)), r.between(1, 6)
		for i := range rows {
			rows[i] = r.text(cols, "()")
		}
		want := false
		var walk func(i, j, balance int)
		walk = func(i, j, balance int) {
			if i == len(rows) || j == cols {
				return
			}
			if rows[i][j] == '(' {
				balance++
			} else {
				balance--
			}
			if balance < 0 {
				return
			}
			want = want || balance == 0 && i == len(rows)-1 && j == cols-1
			walk(i+1, j, balance)
			walk(i, j+1, balance)
		}
		walk(0, 0, 0)
		seen[want]++
		equal(t, hasValidPath(board(rows...)), want, rows)
	}
	ok(t, seen[true] > 200 && seen[false] > 200, seen)
}

func TestLarge(t *testing.T) {
	rows := make([]string, 100)
	for i := range rows {
		rows[i] = strings.Repeat("(", 99)
	}
	equal(t, hasValidPath(board(rows...)), false)
	// The first 99 cells of any path open and the last 99 close.
	for i := range rows {
		row := []byte(rows[i])
		for j := range row {
			if i+j >= 99 {
				row[j] = ')'
			}
		}
		rows[i] = string(row)
	}
	equal(t, within(t, 20, func() bool { return hasValidPath(board(rows...)) }), true)
}
