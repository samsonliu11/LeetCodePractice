package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxOutput(6, [][]int{{0, 1}, {1, 2}, {1, 3}, {3, 4}, {3, 5}}, []int{9, 8, 7, 6, 10, 5}), int64(24))
	equal(t, maxOutput(3, [][]int{{0, 1}, {1, 2}}, []int{1, 1, 1}), int64(2))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(1, 9)
		edges, price := r.tree(n), r.ints(n, 1, r.pick(2, 9, 100000))
		distance, want := distances(n, edges), 0
		for a := range n {
			for b := range n {
				sum := -price[a]
				for v := range n {
					if distance[a][v]+distance[v][b] == distance[a][b] {
						sum += price[v]
					}
				}
				want = max(want, sum)
			}
		}
		equal(t, maxOutput(n, edges, price), int64(want), edges, price)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	price := r.ints(n, 100000, 100000)
	equal(t, within(t, 500, func() int64 { return maxOutput(n, line(n), price) }), int64(99999*100000))
	equal(t, within(t, 500, func() int64 { return maxOutput(n, star(n), price) }), int64(200000))
}
