package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxProfit(2, []int{1, 2}, []int{4, 3}, [][]int{{1, 2}}, 3), 5)
	equal(t, maxProfit(2, []int{3, 4}, []int{5, 8}, [][]int{{1, 2}}, 4), 4)
	equal(t, maxProfit(3, []int{4, 6, 8}, []int{7, 9, 11}, [][]int{{1, 2}, {1, 3}}, 10), 10)
	equal(t, maxProfit(3, []int{5, 2, 3}, []int{8, 5, 6}, [][]int{{1, 2}, {2, 3}}, 7), 12)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 800 {
		n := r.between(1, 8)
		present, future, budget := r.ints(n, 1, 9), r.ints(n, 1, 12), r.between(1, 25)
		var hierarchy [][]int
		boss := make([]int, n)
		for v := 1; v < n; v++ {
			boss[v] = r.Intn(v)
			hierarchy = append(hierarchy, []int{boss[v] + 1, v + 1})
		}
		want := 0
		for mask := range 1 << n {
			cost, profit := 0, 0
			for v := range n {
				if mask>>v&1 == 1 {
					price := present[v]
					if v > 0 && mask>>boss[v]&1 == 1 {
						price /= 2
					}
					cost += price
					profit += future[v] - price
				}
			}
			if cost <= budget {
				want = max(want, profit)
			}
		}
		equal(t, maxProfit(n, present, future, hierarchy, budget), want, present, future, hierarchy, budget)
	}
}

func TestLarge(t *testing.T) {
	n := 160
	present, future := make([]int, n), make([]int, n)
	for i := range present {
		present[i], future[i] = 2, 50
	}
	path := shift(line(n), 1)
	// The first stock costs 2, all others 1.
	equal(t, within(t, 50, func() int { return maxProfit(n, present, future, path, 160) }), 48+158*49)
	equal(t, within(t, 50, func() int { return maxProfit(n, present, future, shift(star(n), 1), 160) }), 48+158*49)
	equal(t, maxProfit(1, []int{50}, []int{1}, nil, 160), 0)
}
