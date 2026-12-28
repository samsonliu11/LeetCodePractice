// Time: O(mn * 3^m)
// Space: O(3^m)
// Topic: Dynamic Programming, Bitmask

func colorTheGrid(m int, n int) int {
	const mod = 1_000_000_007
	size := 1
	for range m {
		size *= 3
	}
	lead := size / 3
	// A state lists the last m painted cells in base 3, newest first; -1 color is "unpainted".
	ways, next := make([]int, size), make([]int, size)
	for state := range size {
		valid := true
		for i, rest := 1, state; i < m; i, rest = i+1, rest/3 {
			valid = valid && rest%3 != rest/3%3
		}
		if valid {
			ways[state] = 1
		}
	}
	for cell := m; cell < m*n; cell++ {
		clear(next)
		for state, count := range ways {
			if count == 0 {
				continue
			}
			// The leading digit is the cell above, the trailing digit the cell to the left.
			left, above := state%3, state/lead
			for color := range 3 {
				if color != left && (cell%m == 0 || color != above) {
					to := state/3 + color*lead
					next[to] = (next[to] + count) % mod
				}
			}
		}
		ways, next = next, ways
	}
	total := 0
	for _, count := range ways {
		total += count
	}
	return total % mod
}
