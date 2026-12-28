package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxProfit([]int{3, 3, 5, 0, 0, 3, 1, 4}), 6)
	equal(t, maxProfit([]int{1, 2, 3, 4, 5}), 4)
	equal(t, maxProfit([]int{7, 6, 4, 3, 1}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		prices := r.ints(r.between(1, 9), 0, r.pick(4, 20, 100000))
		n, want := len(prices), 0
		for a := range n {
			for b := a; b < n; b++ {
				for c := b; c < n; c++ {
					for d := c; d < n; d++ {
						want = max(want, prices[b]-prices[a]+prices[d]-prices[c])
					}
				}
			}
		}
		equal(t, maxProfit(prices), want, prices)
	}
}

func TestLarge(t *testing.T) {
	prices := make([]int, 100000)
	for i := range prices {
		prices[i] = i % 2 * 100000
	}
	equal(t, within(t, 20, func() int { return maxProfit(prices) }), 200000)
	equal(t, maxProfit([]int{5}), 0)
}
