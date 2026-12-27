package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, movesToChessboard([][]int{{0, 1, 1, 0}, {0, 1, 1, 0}, {1, 0, 0, 1}, {1, 0, 0, 1}}), 2)
	equal(t, movesToChessboard([][]int{{0, 1}, {1, 0}}), 0)
	equal(t, movesToChessboard([][]int{{1, 0}, {1, 0}}), -1)
}

func TestExhaustive(t *testing.T) {
	for n := 2; n <= 4; n++ {
		steps, queue := map[int]int{}, []int{}
		for parity := range 2 {
			board := 0
			for cell := range n * n {
				board |= (cell/n + cell%n + parity) % 2 << cell
			}
			steps[board] = 0
			queue = append(queue, board)
		}
		for len(queue) > 0 {
			board := queue[0]
			queue = queue[1:]
			for a := range n {
				for b := range a {
					rowSwap, colSwap := 0, 0
					for cell := range n * n {
						r, c := cell/n, cell%n
						swap := func(x int) int {
							switch x {
							case a:
								return b
							case b:
								return a
							}
							return x
						}
						rowSwap |= board >> (swap(r)*n + c) & 1 << cell
						colSwap |= board >> (r*n + swap(c)) & 1 << cell
					}
					for _, next := range []int{rowSwap, colSwap} {
						if _, seen := steps[next]; !seen {
							steps[next] = steps[board] + 1
							queue = append(queue, next)
						}
					}
				}
			}
		}
		for code := range 1 << (n * n) {
			board := make([][]int, n)
			for cell := range n * n {
				board[cell/n] = append(board[cell/n], code>>cell&1)
			}
			want, solvable := steps[code]
			if !solvable {
				want = -1
			}
			equal(t, movesToChessboard(board), want, board)
		}
	}
}

func TestLarge(t *testing.T) {
	board := make([][]int, 30)
	for i := range board {
		for j := range 30 {
			board[i] = append(board[i], (i/15+j/15)%2)
		}
	}
	equal(t, movesToChessboard(board), 14)
}
