package solution

import (
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, pathsWithMaxScore([]string{"E23", "2X2", "12S"}), []int{7, 1})
	equal(t, pathsWithMaxScore([]string{"E12", "1X1", "21S"}), []int{4, 2})
	equal(t, pathsWithMaxScore([]string{"E11", "XXX", "11S"}), []int{0, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(2, 5)
		board := make([]string, n)
		for i := range board {
			board[i] = r.text(n, "1239XX"[:r.pick(2, 5, 6)])
		}
		board[0] = "E" + board[0][1:]
		board[n-1] = board[n-1][:n-1] + "S"
		most, count := 0, 0
		var walk func(i, j, sum int)
		walk = func(i, j, sum int) {
			if i < 0 || j < 0 || board[i][j] == 'X' {
				return
			}
			if board[i][j] == 'E' {
				if sum > most {
					most, count = sum, 0
				}
				if sum == most {
					count++
				}
				return
			}
			if board[i][j] != 'S' {
				sum += int(board[i][j] - '0')
			}
			walk(i-1, j, sum)
			walk(i, j-1, sum)
			walk(i-1, j-1, sum)
		}
		walk(n-1, n-1, 0)
		equal(t, pathsWithMaxScore(board), []int{most, count}, board)
	}
}

func TestLarge(t *testing.T) {
	board := make([]string, 100)
	for i := range board {
		board[i] = strings.Repeat("9", 100)
	}
	board[0], board[99] = "E"+board[0][1:], board[99][1:]+"S"
	// The best paths avoid diagonals, so there are C(198, 99) of them.
	row := []int{1}
	for range 198 {
		next := append([]int{1}, row...)
		for i := 1; i < len(row); i++ {
			next[i] = (row[i-1] + row[i]) % 1_000_000_007
		}
		row = next
	}
	equal(t, within(t, 20, func() []int { return pathsWithMaxScore(board) }), []int{197 * 9, row[99]})
}
