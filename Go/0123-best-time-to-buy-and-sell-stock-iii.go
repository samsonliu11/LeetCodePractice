// Time: O(n)
// Space: O(1)
// Topic: Array, Dynamic Programming

import "math"

func maxProfit(prices []int) int {
	// Balances after each step; every step may happen on the same day as the previous one.
	firstBuy, firstSell := math.MinInt, 0
	secondBuy, secondSell := math.MinInt, 0
	for _, price := range prices {
		firstBuy = max(firstBuy, -price)
		firstSell = max(firstSell, firstBuy+price)
		secondBuy = max(secondBuy, firstSell-price)
		secondSell = max(secondSell, secondBuy+price)
	}
	return secondSell
}
