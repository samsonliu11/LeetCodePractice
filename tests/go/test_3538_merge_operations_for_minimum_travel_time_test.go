package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minTravelTime(10, 4, 1, []int{0, 3, 8, 10}, []int{5, 8, 3, 6}), 62)
	equal(t, minTravelTime(5, 5, 1, []int{0, 1, 2, 3, 5}, []int{8, 3, 9, 3, 3}), 34)
	equal(t, minTravelTime(1, 2, 0, []int{0, 1}, []int{7, 9}), 7)
}

// simulate performs the merges literally, in every order.
func simulate(k int, position, time []int) int {
	if k == 0 {
		total := 0
		for i := 1; i < len(position); i++ {
			total += (position[i] - position[i-1]) * time[i-1]
		}
		return total
	}
	best := 1 << 60
	for i := 1; i+1 < len(position); i++ {
		merged := slices.Delete(slices.Clone(time), i, i+1)
		merged[i] += time[i]
		best = min(best, simulate(k-1, slices.Delete(slices.Clone(position), i, i+1), merged))
	}
	return best
}

func road(r random, n, l int) []int {
	position := append(sorted(r.Perm(l - 1)[:n-2]), l-1)
	for i := range position {
		position[i]++
	}
	return append([]int{0}, position...)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n := r.between(2, 8)
		l := r.between(n-1, r.pick(n, 30, 1000))
		k := r.between(0, min(n-2, 5))
		position, time := road(r, n, l), r.ints(n, 1, r.pick(2, 12))
		equal(t, minTravelTime(l, n, k, position, time), simulate(k, position, time), l, k, position, time)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n, l, k = 50, 100000, 10
	position, time := road(r, n, l), r.ints(n, 1, 2)
	got := within(t, 30, func() int { return minTravelTime(l, n, k, position, time) })
	ok(t, got >= l && got <= 22*l, got)
	// Merging into the last sign is free here, because its rate is never used.
	for i := range n {
		position[i], time[i] = i, 2
	}
	equal(t, within(t, 30, func() int { return minTravelTime(n-1, n, k, position, time) }), 2*(n-1))
}
