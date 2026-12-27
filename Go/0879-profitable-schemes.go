// Time: O(c * n * p), where c is the number of crimes and p the required profit
// Space: O(np)
// Topic: Dynamic Programming, Knapsack

func profitableSchemes(n int, minProfit int, group []int, profit []int) int {
	const mod = 1_000_000_007
	// ways[m][p] counts schemes with exactly m members and profit p, where p is capped.
	ways := make([][]int, n+1)
	for m := range ways {
		ways[m] = make([]int, minProfit+1)
	}
	ways[0][0] = 1
	for i, size := range group {
		for m := n; m >= size; m-- {
			for p, count := range ways[m-size] {
				if count > 0 {
					reached := min(minProfit, p+profit[i])
					ways[m][reached] = (ways[m][reached] + count) % mod
				}
			}
		}
	}
	total := 0
	for _, row := range ways {
		total += row[minProfit]
	}
	return total % mod
}
