package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxProfit(2, []int{2, 4, 1}), 2)
	equal(t, maxProfit(2, []int{3, 2, 6, 5, 0, 3}), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		prices, k := r.ints(r.between(1, 10), 0, r.pick(4, 20, 1000)), r.between(1, 5)
		// Decide day by day whether to trade.
		var trade func(day, left, held int) int
		trade = func(day, left, held int) int {
			if day == len(prices) {
				return 0
			}
			best := trade(day+1, left, held)
			if held >= 0 {
				best = max(best, prices[day]-held+trade(day, left, -1))
			} else if left > 0 {
				best = max(best, trade(day+1, left-1, prices[day]))
			}
			return best
		}
		equal(t, maxProfit(k, prices), trade(0, k, -1), k, prices)
	}
}

func TestLarge(t *testing.T) {
	prices := make([]int, 1000)
	for i := range prices {
		prices[i] = i % 2 * 1000
	}
	equal(t, within(t, 20, func() int { return maxProfit(100, prices) }), 100000)
	equal(t, maxProfit(1, []int{3}), 0)
}
