// Time: O(a^2 * b^2), where a <= b are the dimensions; sorted insertion moves up to b sums
// Space: O(b)
// Topic: Prefix Sum, Binary Search, Matrix

import (
	"math"
	"slices"
	"sort"
)

func maxSumSubmatrix(matrix [][]int, k int) int {
	rows, cols := len(matrix), len(matrix[0])
	at := func(short, long int) int { return matrix[short][long] }
	if rows > cols {
		rows, cols = cols, rows
		at = func(short, long int) int { return matrix[long][short] }
	}
	best := math.MinInt
	for top := range rows {
		strip := make([]int, cols)
		for bottom := top; bottom < rows; bottom++ {
			// seen keeps the prefix sums of the strip sorted.
			seen, sum := make([]int, 1, cols+1), 0
			for i := range strip {
				strip[i] += at(bottom, i)
				sum += strip[i]
				if j := sort.SearchInts(seen, sum-k); j < len(seen) {
					best = max(best, sum-seen[j])
				}
				seen = slices.Insert(seen, sort.SearchInts(seen, sum), sum)
			}
			if best == k {
				return k
			}
		}
	}
	return best
}
