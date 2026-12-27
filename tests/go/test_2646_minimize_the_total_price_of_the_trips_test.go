package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumTotalPrice(4, [][]int{{0, 1}, {1, 2}, {1, 3}}, []int{2, 2, 10, 6}, [][]int{{0, 3}, {2, 1}, {2, 3}}), 23)
	equal(t, minimumTotalPrice(2, [][]int{{0, 1}}, []int{2, 2}, [][]int{{0, 0}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 9)
		edges, price, trips := r.tree(n), r.ints(n, 1, r.pick(2, 500)), r.grid(r.between(1, 6), 2, 0, n-1)
		for i := range price {
			price[i] *= 2
		}
		distance, want := distances(n, edges), 1<<30
		for mask := range 1 << n {
			independent, sum := true, 0
			for _, e := range edges {
				independent = independent && mask>>e[0]&(mask>>e[1])&1 == 0
			}
			for _, trip := range trips {
				for v := range n {
					if distance[trip[0]][v]+distance[v][trip[1]] == distance[trip[0]][trip[1]] {
						sum += price[v] >> (mask >> v & 1)
					}
				}
			}
			if independent {
				want = min(want, sum)
			}
		}
		equal(t, minimumTotalPrice(n, edges, price, trips), want, edges, price, trips)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	trips := make([][]int, 100)
	for i := range trips {
		trips[i] = []int{0, 49}
	}
	equal(t, within(t, 50, func() int { return minimumTotalPrice(50, line(50), r.ints(50, 1000, 1000), trips) }), 100*37500)
}
