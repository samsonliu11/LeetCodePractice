package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumValueSum([][]int{{-3, 1, 1, 1}, {-3, 1, -3, 1}, {-3, 2, 1, 1}}), int64(4))
	equal(t, maximumValueSum([][]int{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}), int64(15))
	equal(t, maximumValueSum([][]int{{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m, n, limit := r.between(3, 6), r.between(3, 6), r.pick(1, 5, 1000000000)
		board := r.grid(m, n, -limit, limit)
		if r.Intn(2) == 0 {
			// Concentrate the large values in a few lines.
			for i := range n {
				board[1][i] += limit
				board[i%m][2] += limit
			}
			for i := range board {
				for j := range board[i] {
					board[i][j] = max(-limit, min(limit, board[i][j]))
				}
			}
		}
		want := math.MinInt
		for a := range m * n {
			for b := range a {
				for c := range b {
					if a/n != b/n && b/n != c/n && a%n != b%n && b%n != c%n && a%n != c%n {
						want = max(want, board[a/n][a%n]+board[b/n][b%n]+board[c/n][c%n])
					}
				}
			}
		}
		equal(t, maximumValueSum(board), int64(want), board)
	}
}

func TestLarge(t *testing.T) {
	board := make([][]int, 500)
	for i := range board {
		board[i] = make([]int, 500)
		for j := range board[i] {
			board[i][j] = i*500 + j
		}
	}
	equal(t, within(t, 100, func() int64 { return maximumValueSum(board) }), int64(249999+249498+248997))
	for i := range board {
		for j := range board[i] {
			board[i][j] = -1000000000
		}
	}
	equal(t, within(t, 100, func() int64 { return maximumValueSum(board) }), int64(-3000000000))
}
