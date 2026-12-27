// Time: O(mn * (m + n))
// Space: O(mn)
// Topic: Dynamic Programming, Matrix

func sellingWood(m int, n int, prices [][]int) int64 {
	value := make([][]int, m+1)
	for h := range value {
		value[h] = make([]int, n+1)
	}
	for _, p := range prices {
		value[p[0]][p[1]] = p[2]
	}
	for h := 1; h <= m; h++ {
		for w := 1; w <= n; w++ {
			best := value[h][w]
			for cut := 1; 2*cut <= h; cut++ {
				best = max(best, value[cut][w]+value[h-cut][w])
			}
			for cut := 1; 2*cut <= w; cut++ {
				best = max(best, value[h][cut]+value[h][w-cut])
			}
			value[h][w] = best
		}
	}
	return int64(value[m][n])
}
