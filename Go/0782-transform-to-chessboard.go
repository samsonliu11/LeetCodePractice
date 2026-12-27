// Time: O(n^2)
// Space: O(1)
// Topic: Matrix, Math, Greedy

func movesToChessboard(board [][]int) int {
	n := len(board)
	// Swaps keep the XOR of the corners of every rectangle, which is 0 on a chessboard.
	for i := range n {
		for j := range n {
			if board[0][0]^board[i][0]^board[0][j]^board[i][j] == 1 {
				return -1
			}
		}
	}
	// arrange returns the swaps that make a line alternate.
	arrange := func(line func(i int) int) int {
		ones, misplaced := 0, 0
		for i := range n {
			ones += line(i)
			misplaced += line(i) ^ i&1
		}
		if ones != n/2 && ones != (n+1)/2 {
			return -1
		}
		other := n - misplaced
		// Swaps fix misplaced entries in pairs; for odd n only one pattern has an even number.
		if misplaced%2 == 1 {
			misplaced = other
		} else if other%2 == 1 {
			other = misplaced
		}
		return min(misplaced, other) / 2
	}
	rows := arrange(func(i int) int { return board[i][0] })
	cols := arrange(func(j int) int { return board[0][j] })
	if rows < 0 || cols < 0 {
		return -1
	}
	return rows + cols
}
