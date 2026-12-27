package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, collectTheCoins([]int{1, 0, 0, 0, 0, 1}, [][]int{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}}), 2)
	equal(t, collectTheCoins([]int{0, 0, 0, 1, 1, 0, 0, 1}, [][]int{{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {5, 6}, {5, 7}}), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(1, 11)
		coins, edges := r.ints(n, 0, r.between(0, 1)), r.tree(n)
		if r.Intn(2) == 0 {
			coins[r.Intn(n)] = 1
		}
		distance, want := distances(n, edges), 2*n
		// An optimal tour walks every edge of some connected set twice.
		for mask := 1; mask < 1<<n; mask++ {
			links, valid := 0, true
			for _, e := range edges {
				links += mask >> e[0] & 1 * (mask >> e[1] & 1)
			}
			for v, coin := range coins {
				covered := coin == 0
				for u := range n {
					covered = covered || mask>>u&1 == 1 && distance[u][v] <= 2
				}
				valid = valid && covered
			}
			if valid && links == bits.OnesCount(uint(mask))-1 {
				want = min(want, 2*links)
			}
		}
		equal(t, collectTheCoins(coins, edges), want, coins, edges)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 30000
	ones := r.ints(n, 1, 1)
	equal(t, within(t, 100, func() int { return collectTheCoins(ones, line(n)) }), 2*(n-5))
	equal(t, within(t, 100, func() int { return collectTheCoins(ones, star(n)) }), 0)
	equal(t, within(t, 100, func() int { return collectTheCoins(r.ints(n, 0, 0), line(n)) }), 0)
}
