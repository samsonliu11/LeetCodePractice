// Time: O(n)
// Space: O(1)
// Topic: String, Greedy, Two Pointers

func longestValidParentheses(s string) int {
	best := 0
	// The forward pass misses blocks with spare openings; the mirrored pass finds those.
	scan := func(start, step int, opening byte) {
		open, closed := 0, 0
		for i := start; i >= 0 && i < len(s); i += step {
			if s[i] == opening {
				open++
			} else {
				closed++
			}
			if open == closed {
				best = max(best, 2*open)
			} else if closed > open {
				open, closed = 0, 0
			}
		}
	}
	scan(0, 1, '(')
	scan(len(s)-1, -1, ')')
	return best
}
