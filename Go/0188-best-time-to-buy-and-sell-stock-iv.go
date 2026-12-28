// Time: O(nk)
// Space: O(k)
// Topic: Array, Dynamic Programming

import "math"

func maxProfit(k int, prices []int) int {
	// More than n/2 profitable transactions are impossible.
	k = min(k, len(prices)/2)
	holding, free := make([]int, k+1), make([]int, k+1)
	for i := range holding {
		holding[i] = math.MinInt
	}
	for _, price := range prices {
		for i := 1; i <= k; i++ {
			holding[i] = max(holding[i], free[i-1]-price)
			free[i] = max(free[i], holding[i]+price)
		}
	}
	return free[k]
}
