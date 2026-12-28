package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumMoney([][]int{{2, 1}, {5, 0}, {4, 2}}), int64(10))
	equal(t, minimumMoney([][]int{{3, 0}, {0, 3}}), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 600 {
		n := r.between(1, 6)
		transactions := r.grid(n, 2, 0, r.pick(3, 10, 1000000000))
		order := make([]int, n)
		for i := range order {
			order[i] = i
		}
		want := 0
		permute(order, func(order []int) {
			balance := 0
			for _, i := range order {
				want = max(want, transactions[i][0]-balance)
				balance += transactions[i][1] - transactions[i][0]
			}
		})
		equal(t, minimumMoney(transactions), int64(want), transactions)
	}
}

func TestLarge(t *testing.T) {
	transactions := make([][]int, 100000)
	for i := range transactions {
		transactions[i] = []int{1000000000, 0}
	}
	equal(t, within(t, 20, func() int64 { return minimumMoney(transactions) }), int64(100000000000000))
	equal(t, minimumMoney([][]int{{0, 0}}), int64(0))
}
