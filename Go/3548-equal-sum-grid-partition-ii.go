// Time: O(mn + v), v = 10^5
// Space: O(mn + v)
// Topic: Matrix, Prefix Sum, Hash Table, Enumeration

import "slices"

func canPartitionGrid(grid [][]int) bool {
	const most = 100000
	total := 0
	for _, row := range grid {
		for _, x := range row {
			total += x
		}
	}
	// possible tries all horizontal cuts and discounts cells above them only.
	possible := func(grid [][]int) bool {
		m, n := len(grid), len(grid[0])
		seen := make([]bool, most+1)
		above := 0
		for i := 0; i < m-1; i++ {
			for _, x := range grid[i] {
				above += x
				seen[x] = true
			}
			extra := 2*above - total
			if extra == 0 {
				return true
			}
			if extra < 0 || extra > most {
				continue
			}
			// A single row or column stays connected only without one of its ends.
			if i > 0 && n > 1 {
				if seen[extra] {
					return true
				}
			} else if extra == grid[0][0] || extra == grid[i][n-1] {
				return true
			}
		}
		return false
	}
	turned := make([][]int, len(grid[0]))
	for j := range turned {
		turned[j] = make([]int, len(grid))
		for i := range grid {
			turned[j][i] = grid[i][j]
		}
	}
	for _, sheet := range [][][]int{slices.Clone(grid), turned} {
		if possible(sheet) {
			return true
		}
		slices.Reverse(sheet)
		if possible(sheet) {
			return true
		}
	}
	return false
}
