package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maximumPoints([][]int{{0, 1}, {1, 2}, {2, 3}}, []int{10, 10, 3, 3}, 5), 11)
	equal(t, maximumPoints([][]int{{0, 1}, {0, 2}}, []int{8, 4, 4}, 0), 16)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(2, 9)
		edges, coins, k := r.tree(n), r.ints(n, 0, r.pick(6, 40, 10000)), r.pick(0, r.between(0, 10), r.between(0, 10000))
		distance, want := distances(n, edges), -1<<60
		for mask := range 1 << n {
			total := 0
			for v, value := range coins {
				for u := range n {
					if u != v && distance[0][u]+distance[u][v] == distance[0][v] && mask>>u&1 == 1 {
						value /= 2
					}
				}
				if mask>>v&1 == 1 {
					total += value / 2
				} else {
					total += value - k
				}
			}
			want = max(want, total)
		}
		equal(t, maximumPoints(edges, coins, k), want, edges, coins, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 100000
	coins := r.ints(n, 10000, 10000)
	equal(t, within(t, 1500, func() int { return maximumPoints(line(n), coins, 0) }), n*10000)
	// Taking the root in full scores nothing but lets every leaf score half of its coins.
	equal(t, within(t, 500, func() int { return maximumPoints(star(n), coins, 10000) }), (n-1)*5000)
}
