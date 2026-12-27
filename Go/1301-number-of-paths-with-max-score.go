// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Matrix

func pathsWithMaxScore(board []string) []int {
	const mod = 1_000_000_007
	n := len(board)
	type result struct{ score, count int }
	// best[c] describes the paths from the start to column c of the current row.
	best := make([]result, n+1)
	for r := n - 1; r >= 0; r-- {
		var diagonal result
		for c := n - 1; c >= 0; c-- {
			var current result
			if r == n-1 && c == n-1 {
				current.count = 1
			}
			for _, from := range []result{best[c], best[c+1], diagonal} {
				if from.count == 0 {
					continue
				}
				if from.score > current.score || current.count == 0 {
					current = result{score: from.score}
				}
				if from.score == current.score {
					current.count += from.count
				}
			}
			switch x := board[r][c]; x {
			case 'X':
				current = result{}
			case 'E', 'S':
			default:
				current.score += int(x - '0')
			}
			current.count %= mod
			diagonal = best[c]
			best[c] = current
		}
		// The column right of the board never holds a path.
		best[n] = result{}
	}
	return []int{best[0].score, best[0].count}
}
