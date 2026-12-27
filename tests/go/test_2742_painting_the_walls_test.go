package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, paintWalls([]int{1, 2, 3, 2}, []int{1, 2, 3, 2}), 3)
	equal(t, paintWalls([]int{2, 3, 4, 2}, []int{1, 1, 1, 1}), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		n := r.between(1, 10)
		cost, time, want := r.ints(n, 1, r.pick(5, 1000000)), r.ints(n, 1, r.pick(1, 3, 500)), 1<<60
		for mask := range 1 << n {
			money, busy := 0, 0
			for i := range n {
				money += cost[i] * (mask >> i & 1)
				busy += time[i] * (mask >> i & 1)
			}
			if busy >= n-bits.OnesCount(uint(mask)) {
				want = min(want, money)
			}
		}
		equal(t, paintWalls(cost, time), want, cost, time)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 50, func() int { return paintWalls(r.ints(500, 1000000, 1000000), r.ints(500, 1, 1)) }), 250000000)
	equal(t, paintWalls([]int{7}, []int{500}), 7)
}
