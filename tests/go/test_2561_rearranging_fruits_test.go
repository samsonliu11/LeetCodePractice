package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCost([]int{4, 2, 2, 2}, []int{1, 4, 1, 2}), int64(1))
	equal(t, minCost([]int{2, 3, 4, 1}, []int{3, 2, 5, 1}), int64(-1))
}

// cheapest relaxes the swap graph over all contents of the two baskets.
func cheapest(basket1, basket2 []int) int64 {
	type state struct{ a, b []int }
	start := state{sorted(basket1), sorted(basket2)}
	cost := map[string]int{fmt.Sprint(start): 0}
	queue := []state{start}
	want := int64(-1)
	for head := 0; head < len(queue); head++ {
		at := queue[head]
		here := cost[fmt.Sprint(at)]
		if slices.Equal(at.a, at.b) && (want < 0 || int64(here) < want) {
			want = int64(here)
		}
		for i := range at.a {
			for j := range at.b {
				next := state{slices.Clone(at.a), slices.Clone(at.b)}
				next.a[i], next.b[j] = next.b[j], next.a[i]
				next.a, next.b = sorted(next.a), sorted(next.b)
				key, price := fmt.Sprint(next), here+min(at.a[i], at.b[j])
				if old, found := cost[key]; !found || price < old {
					cost[key] = price
					queue = append(queue, next)
				}
			}
		}
	}
	return want
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		n := r.between(1, 4)
		var all []int
		for range n {
			x := r.between(1, 9)
			all = append(all, x, x)
		}
		if r.Intn(6) == 0 {
			all[0]++
		}
		r.Shuffle(2*n, func(i, j int) { all[i], all[j] = all[j], all[i] })
		equal(t, minCost(all[:n], all[n:]), cheapest(all[:n], all[n:]), all[:n], all[n:])
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	a, b := make([]int, n), make([]int, n)
	for i := range n {
		a[i], b[i] = 1000000000-i/2, 500000000-i/2
	}
	low := 500000000 - (n/2 - 1)
	want := 0
	for i := range n / 2 {
		want += low + i
	}
	equal(t, within(t, 150, func() int64 { return minCost(a, b) }), int64(want))
	a[0], a[1], b[0], b[1] = 1, 7, 1, 7
	equal(t, minCost(a, b), int64(2*(n/2-1)))
}
