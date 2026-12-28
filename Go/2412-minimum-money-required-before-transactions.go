// Time: O(n)
// Space: O(1)
// Topic: Array, Greedy

func minimumMoney(transactions [][]int) int64 {
	losses, peak := 0, 0
	for _, t := range transactions {
		cost, cashback := t[0], t[1]
		losses += max(cost-cashback, 0)
		// After all other losses, a losing deal still needs its cashback up front, a gaining one its cost.
		peak = max(peak, min(cost, cashback))
	}
	return int64(losses + peak)
}
