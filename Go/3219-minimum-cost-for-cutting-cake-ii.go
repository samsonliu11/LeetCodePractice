// Time: O(m log m + n log n)
// Space: O(m + n)
// Topic: Array, Greedy, Sorting

import "slices"

func minimumCost(m int, n int, horizontalCut []int, verticalCut []int) int64 {
	rows, cols := slices.Clone(horizontalCut), slices.Clone(verticalCut)
	slices.Sort(rows)
	slices.Sort(cols)
	// The dearest line goes first, while it crosses the fewest pieces.
	total := 0
	for i, j := len(rows)-1, len(cols)-1; i >= 0 || j >= 0; {
		if j < 0 || i >= 0 && rows[i] >= cols[j] {
			total += rows[i] * (len(cols) - j)
			i--
		} else {
			total += cols[j] * (len(rows) - i)
			j--
		}
	}
	return int64(total)
}
