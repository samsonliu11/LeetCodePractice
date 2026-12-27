package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, placedCoins([][]int{{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}}, []int{1, 2, 3, 4, 5, 6}), []int64{120, 1, 1, 1, 1, 1})
	equal(t, placedCoins([][]int{{0, 1}, {0, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 6}, {2, 7}, {2, 8}}, []int{1, 4, 2, 3, 5, 7, 8, -4, 2}), []int64{280, 140, 32, 1, 1, 1, 1, 1, 1})
	equal(t, placedCoins([][]int{{0, 1}, {0, 2}}, []int{1, 2, -2}), []int64{0, 1, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(2, 10)
		edges, cost := r.tree(n), make([]int, n)
		for i := range cost {
			cost[i] = r.between(1, r.pick(4, 10000)) * r.pick(-1, 1)
		}
		distance, want := distances(n, edges), make([]int64, n)
		for v := range want {
			var inside []int
			for u := range n {
				if distance[0][v]+distance[v][u] == distance[0][u] {
					inside = append(inside, cost[u])
				}
			}
			if len(inside) < 3 {
				want[v] = 1
			}
			for a := range inside {
				for b := range a {
					for c := range b {
						want[v] = max(want[v], int64(inside[a]*inside[b]*inside[c]))
					}
				}
			}
		}
		equal(t, placedCoins(edges, cost), want, edges, cost)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 20000
	cost := r.ints(n, -10000, -10000)
	cost[n-1] = 10000
	equal(t, within(t, 200, func() []int64 { return placedCoins(line(n), cost) })[0], int64(1e12))
	equal(t, within(t, 200, func() []int64 { return placedCoins(star(n), cost) })[0], int64(1e12))
}
