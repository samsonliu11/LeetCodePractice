package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minCost([]int{0, 0, 0, 0, 0}, [][]int{{1, 10}, {10, 1}, {10, 1}, {1, 10}, {5, 1}}, 5, 2, 3), 9)
	equal(t, minCost([]int{0, 2, 1, 2, 0}, [][]int{{1, 10}, {10, 1}, {10, 1}, {1, 10}, {5, 1}}, 5, 2, 3), 11)
	equal(t, minCost([]int{3, 1, 2, 3}, [][]int{{1, 1, 1}, {1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 4, 3, 3), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m, n := r.between(1, 6), r.between(1, 4)
		houses, cost, target := r.ints(m, -2, n), r.grid(m, n, 1, 20), r.between(1, m)
		for i := range houses {
			houses[i] = max(houses[i], 0)
		}
		want := -1
		var paint func(i, last, groups, sum int)
		paint = func(i, last, groups, sum int) {
			if i == m {
				if groups == target && (want < 0 || sum < want) {
					want = sum
				}
				return
			}
			for c := 1; c <= n; c++ {
				if houses[i] > 0 && houses[i] != c {
					continue
				}
				g, s := groups, sum
				if c != last {
					g++
				}
				if houses[i] == 0 {
					s += cost[i][c-1]
				}
				paint(i+1, c, g, s)
			}
		}
		paint(0, 0, 0, 0)
		equal(t, minCost(houses, cost, m, n, target), want, houses, cost, target)
	}
}

func TestLarge(t *testing.T) {
	m, n := 100, 20
	houses, cost := make([]int, m), make([][]int, m)
	for i := range cost {
		cost[i] = make([]int, n)
		for c := range cost[i] {
			cost[i][c] = 10000
		}
	}
	equal(t, within(t, 20, func() int { return minCost(houses, cost, m, n, 100) }), 1000000)
	for i := range houses {
		houses[i] = 20
	}
	equal(t, minCost(houses, cost, m, n, 1), 0)
	equal(t, minCost(houses, cost, m, n, 2), -1)
	equal(t, minCost([]int{0, 0}, [][]int{{3}, {4}}, 2, 1, 2), -1)
}
