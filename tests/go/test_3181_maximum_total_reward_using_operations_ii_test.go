package solution

import (
	"maps"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxTotalReward([]int{1, 1, 3, 3}), 4)
	equal(t, maxTotalReward([]int{1, 6, 4, 3, 2}), 11)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		top := r.pick(8, 150, 400)
		values := r.ints(r.between(1, 14), 1, top)
		totals := map[int]bool{0: true}
		order := slices.Clone(values)
		slices.Sort(order)
		for _, v := range order {
			for _, total := range slices.Collect(maps.Keys(totals)) {
				if total < v {
					totals[total+v] = true
				}
			}
		}
		equal(t, maxTotalReward(values), slices.Max(slices.Collect(maps.Keys(totals))), values)
	}
}

func TestOrders(t *testing.T) {
	// Small cases against every order of taking rewards, without assuming ascending order.
	r := newRandom()
	for round := 0; round < 500; round++ {
		values, want := r.ints(r.between(1, 6), 1, 9), 0
		var take func(used, total int)
		take = func(used, total int) {
			want = max(want, total)
			for i, v := range values {
				if used>>i&1 == 0 && v > total {
					take(used|1<<i, total+v)
				}
			}
		}
		take(0, 0)
		equal(t, maxTotalReward(values), want, values)
	}
}

func TestLarge(t *testing.T) {
	values := make([]int, 50000)
	for i := range values {
		values[i] = i + 1
	}
	equal(t, within(t, 200, func() int { return maxTotalReward(values) }), 99999)
	for i := range values {
		values[i] = 50000
	}
	equal(t, maxTotalReward(values), 50000)
	for i := range values {
		values[i] = 25000 + i%25001
	}
	equal(t, within(t, 200, func() int { return maxTotalReward(values) }), 99999)
}
