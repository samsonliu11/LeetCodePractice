// Time: O((b + h)^h * c^h) in the worst case, far less with memoization; b, h = lengths, c = colors
// Space: O(s), s = reachable pairs of row and hand
// Topic: String, Breadth-First Search, Memoization

import "slices"

func findMinStep(board string, hand string) int {
	type state struct{ board, hand string }
	balls := []byte(hand)
	slices.Sort(balls)
	start := state{board, string(balls)}
	seen := map[state]bool{start: true}
	level := []state{start}
	for steps := 1; len(level) > 0 && steps <= len(hand); steps++ {
		var next []state
		for _, s := range level {
			for h := range len(s.hand) {
				if h > 0 && s.hand[h] == s.hand[h-1] {
					continue
				}
				ball, rest := s.hand[h], s.hand[:h]+s.hand[h+1:]
				for i := range len(s.board) + 1 {
					// Inserting before or after an equal ball gives the same row.
					if i > 0 && s.board[i-1] == ball {
						continue
					}
					// Other useful places touch an equal ball or split a pair.
					touches := i < len(s.board) && s.board[i] == ball
					splits := i > 0 && i < len(s.board) && s.board[i-1] == s.board[i]
					if !touches && !splits {
						continue
					}
					to := state{collapse(s.board[:i], string(ball)+s.board[i:]), rest}
					if to.board == "" {
						return steps
					}
					if !seen[to] {
						seen[to] = true
						next = append(next, to)
					}
				}
			}
		}
		level = next
	}
	return -1
}

// collapse removes groups around the seam between left and right until none is left.
func collapse(left, right string) string {
	for len(right) > 0 {
		ball := right[0]
		i, j := len(left), 0
		for i > 0 && left[i-1] == ball {
			i--
		}
		for j < len(right) && right[j] == ball {
			j++
		}
		if len(left)-i+j < 3 {
			break
		}
		left, right = left[:i], right[j:]
	}
	return left + right
}
