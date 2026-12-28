package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxCandies([]int{1, 0, 1, 0}, []int{7, 5, 4, 100}, [][]int{{}, {}, {1}, {}}, [][]int{{1, 2}, {3}, {}, {}}, []int{0}), 16)
	equal(t, maxCandies([]int{1, 0, 0, 0, 0, 0}, []int{1, 1, 1, 1, 1, 1}, [][]int{{1, 2, 3, 4, 5}, {}, {}, {}, {}, {}}, [][]int{{1, 2, 3, 4, 5}, {}, {}, {}, {}, {}}, []int{0}), 6)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n := r.between(1, 8)
		status, candies := r.ints(n, 0, 1), r.ints(n, 1, 20)
		keys, inside := make([][]int, n), make([][]int, n)
		var first []int
		for i := range n {
			keys[i] = r.Perm(n)[:r.Intn(3)%(n+1)]
			switch holder := r.between(-1, i-1); {
			case holder >= 0:
				inside[holder] = append(inside[holder], i)
			case r.Intn(2) == 0:
				first = append(first, i)
			}
		}
		// Sweep all boxes until nothing changes.
		open, have, taken, want := slices.Clone(status), make([]bool, n), make([]bool, n), 0
		for _, b := range first {
			have[b] = true
		}
		for changed := true; changed; {
			changed = false
			for b := range n {
				if have[b] && open[b] == 1 && !taken[b] {
					taken[b], changed = true, true
					want += candies[b]
					for _, k := range keys[b] {
						open[k] = 1
					}
					for _, c := range inside[b] {
						have[c] = true
					}
				}
			}
		}
		equal(t, maxCandies(status, candies, keys, inside, first), want, status, candies, keys, inside, first)
	}
}

func TestLarge(t *testing.T) {
	n := 1000
	status, candies := make([]int, n), make([]int, n)
	keys, inside := make([][]int, n), make([][]int, n)
	for i := range n {
		candies[i] = 1000
		for k := range n {
			keys[i] = append(keys[i], k)
		}
		if i > 0 {
			inside[i-1] = []int{i}
		}
	}
	equal(t, maxCandies(status, candies, keys, inside, []int{0}), 0)
	status[0] = 1
	equal(t, within(t, 100, func() int { return maxCandies(status, candies, keys, inside, []int{0}) }), 1000000)
	equal(t, maxCandies(status, candies, keys, inside, nil), 0)
}
