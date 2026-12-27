// Time: O(n^2)
// Space: O(n^2)
// Topic: Breadth-First Search, Matrix

func minimumMoves(grid [][]int) int {
	n := len(grid)
	empty := func(r, c int) bool { return r < n && c < n && grid[r][c] == 0 }
	// A state is the upper left cell of the snake and whether it is vertical.
	type state struct{ r, c, vertical int }
	seen := map[state]bool{{}: true}
	level := []state{{}}
	for moves := 0; len(level) > 0; moves++ {
		var next []state
		visit := func(s state) {
			if !seen[s] {
				seen[s] = true
				next = append(next, s)
			}
		}
		for _, s := range level {
			r, c := s.r, s.c
			if s == (state{n - 1, n - 2, 0}) {
				return moves
			}
			// Sideways moves and rotations need the same two cells to be empty.
			if s.vertical == 0 {
				if empty(r, c+2) {
					visit(state{r, c + 1, 0})
				}
				if empty(r+1, c) && empty(r+1, c+1) {
					visit(state{r + 1, c, 0})
					visit(state{r, c, 1})
				}
				continue
			}
			if empty(r+2, c) {
				visit(state{r + 1, c, 1})
			}
			if empty(r, c+1) && empty(r+1, c+1) {
				visit(state{r, c + 1, 1})
				visit(state{r, c, 0})
			}
		}
		level = next
	}
	return -1
}
