// Time: O(m * k * log^2(k))
// Space: O(k log k)
// Topic: Array, Matrix, Sorting

import "slices"

func kthSmallest(mat [][]int, k int) int {
	sums := []int{0}
	var merged []int
	for _, row := range mat {
		merged = merged[:0]
		// Sum i with entry j has at least (i+1)(j+1)-1 sums no larger than it.
		for i, sum := range sums {
			for j := 0; j < len(row) && (i+1)*(j+1) <= k; j++ {
				merged = append(merged, sum+row[j])
			}
		}
		slices.Sort(merged)
		sums = append(sums[:0], merged[:min(k, len(merged))]...)
	}
	return sums[k-1]
}
