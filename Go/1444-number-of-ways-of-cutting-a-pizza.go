// Time: O(k * mn * (m + n))
// Space: O(mn)
// Topic: Dynamic Programming, Prefix Sum, Matrix

func ways(pizza []string, k int) int {
	const mod = 1_000_000_007
	rows, cols := len(pizza), len(pizza[0])
	// apples[r][c] counts the apples in the piece whose upper left cell is (r, c).
	apples, count := make([][]int, rows+1), make([][]int, rows+1)
	for r := range apples {
		apples[r], count[r] = make([]int, cols+1), make([]int, cols+1)
	}
	for r := rows - 1; r >= 0; r-- {
		for c := cols - 1; c >= 0; c-- {
			apples[r][c] = apples[r+1][c] + apples[r][c+1] - apples[r+1][c+1]
			if pizza[r][c] == 'A' {
				apples[r][c]++
			}
			count[r][c] = min(1, apples[r][c])
		}
	}
	for range k - 1 {
		// Cuts only refer to cells further down or right, so the table can be updated in place.
		for r := range rows {
			for c := range cols {
				total := 0
				for below := r + 1; below < rows; below++ {
					if apples[below][c] < apples[r][c] {
						total += count[below][c]
					}
				}
				for right := c + 1; right < cols; right++ {
					if apples[r][right] < apples[r][c] {
						total += count[r][right]
					}
				}
				count[r][c] = total % mod
			}
		}
	}
	return count[0][0]
}
