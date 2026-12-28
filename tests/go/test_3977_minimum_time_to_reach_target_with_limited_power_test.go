package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minTimeMaxPower(5, [][]int{{0, 1, 1}, {1, 4, 1}, {0, 2, 1}, {2, 3, 1}, {3, 4, 1}}, 4, []int{2, 3, 1, 1, 1}, 0, 4), []int64{3, 0})
	equal(t, minTimeMaxPower(3, [][]int{{0, 1, 2}, {1, 2, 2}, {2, 0, 2}}, 3, []int{1, 1, 1}, 1, 1), []int64{0, 3})
	equal(t, minTimeMaxPower(4, [][]int{{0, 1, 3}, {2, 3, 4}}, 3, []int{1, 1, 1, 1}, 0, 3), []int64{-1, -1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 5)
		edges := make([][]int, r.between(0, 8))
		for i := range edges {
			edges[i] = []int{r.Intn(n), r.Intn(n), r.between(1, 4)}
		}
		power, cost, source, target := r.between(1, 9), r.ints(n, 1, 4), r.Intn(n), r.Intn(n)
		want := []int64{-1, -1}
		// Walk every path the power allows.
		var walk func(v, left, time int)
		walk = func(v, left, time int) {
			if v == target && (want[0] < 0 || int64(time) < want[0] || int64(time) == want[0] && int64(left) > want[1]) {
				want = []int64{int64(time), int64(left)}
			}
			for _, e := range edges {
				if e[0] == v && cost[v] <= left {
					walk(e[1], left-cost[v], time+e[2])
				}
			}
		}
		walk(source, power, 0)
		equal(t, minTimeMaxPower(n, edges, power, cost, source, target), want, n, edges, power, cost, source, target)
	}
}

func TestLarge(t *testing.T) {
	n := 1000
	cost, path := make([]int, n), make([][]int, n-1)
	for i := range n {
		cost[i] = 1
		if i > 0 {
			path[i-1] = []int{i - 1, i, 1000000000}
		}
	}
	equal(t, within(t, 200, func() []int64 { return minTimeMaxPower(n, path, 1000, cost, 0, n-1) }), []int64{999000000000, 1})
	equal(t, minTimeMaxPower(n, path, 998, cost, 0, n-1), []int64{-1, -1})
	r := newRandom()
	dense := make([][]int, 1000)
	for i := range dense {
		dense[i] = []int{r.Intn(30), r.Intn(30), r.between(1, 1000000000)}
	}
	within(t, 200, func() []int64 { return minTimeMaxPower(n, dense, 1000, cost, 0, 29) })
}
