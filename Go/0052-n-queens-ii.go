// Time: O(n!)
// Space: O(n)
// Topic: Backtracking, Bitmask

func totalNQueens(n int) int {
	var place func(columns, down, up int) int
	place = func(columns, down, up int) int {
		if columns == 1<<n-1 {
			return 1
		}
		count := 0
		for free := (1<<n - 1) &^ (columns | down | up); free > 0; free &= free - 1 {
			queen := free & -free
			count += place(columns|queen, (down|queen)<<1, (up|queen)>>1)
		}
		return count
	}
	return place(0, 0, 0)
}
