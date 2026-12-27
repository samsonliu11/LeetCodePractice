// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Greedy

func maxSizeSlices(slices []int) int {
	// Any n slices without two neighbors on the circle can be collected, so solve the linear
	// problem twice, once without each end.
	pick := func(row []int) int {
		count := len(slices) / 3
		best, previous := make([]int, count+1), make([]int, count+1)
		for i, x := range row {
			// previous holds the results two slices back and becomes the current row.
			for taken := min(count, i/2+1); taken > 0; taken-- {
				previous[taken] = max(best[taken], previous[taken-1]+x)
			}
			best, previous = previous, best
		}
		return best[count]
	}
	return max(pick(slices[1:]), pick(slices[:len(slices)-1]))
}
