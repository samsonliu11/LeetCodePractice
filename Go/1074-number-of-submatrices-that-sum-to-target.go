// Time: O(m^2 * n)
// Space: O(n)
// Topic: Prefix Sum, Hash Table, Matrix

func numSubmatrixSumTarget(matrix [][]int, target int) int {
	count := 0
	for top := range matrix {
		strip := make([]int, len(matrix[0]))
		for _, row := range matrix[top:] {
			seen := make(map[int]int, len(row)+1)
			seen[0] = 1
			sum := 0
			for i, x := range row {
				strip[i] += x
				sum += strip[i]
				count += seen[sum-target]
				seen[sum]++
			}
		}
	}
	return count
}
