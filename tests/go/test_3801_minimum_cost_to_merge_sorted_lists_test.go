package solution

import (
	"math"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minMergeCost([][]int{{1, 3, 5}, {2, 4}, {6, 7, 8}}), int64(18))
	equal(t, minMergeCost([][]int{{1, 1, 5}, {1, 4, 7, 8}}), int64(10))
	equal(t, minMergeCost([][]int{{1}, {3}}), int64(4))
	equal(t, minMergeCost([][]int{{1}, {1}}), int64(2))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		lists := make([][]int, r.between(2, 5))
		for i := range lists {
			lists[i] = sorted(r.ints(r.between(1, 5), -r.pick(3, 50), 50))
		}
		var merge func(lists [][]int) int
		merge = func(lists [][]int) int {
			if len(lists) == 1 {
				return 0
			}
			best := math.MaxInt
			for i, a := range lists {
				for j, b := range lists[:i] {
					joined := sorted(append(slices.Clone(a), b...))
					next := [][]int{joined}
					for k, list := range lists {
						if k != i && k != j {
							next = append(next, list)
						}
					}
					gap := a[(len(a)-1)/2] - b[(len(b)-1)/2]
					best = min(best, len(joined)+max(gap, -gap)+merge(next))
				}
			}
			return best
		}
		equal(t, minMergeCost(lists), int64(merge(lists)), lists)
	}
}

func TestLarge(t *testing.T) {
	lists := make([][]int, 12)
	for i := range lists {
		lists[i] = make([]int, 166)
	}
	// Equal medians leave only the lengths: four lists on level 3 and eight on level 4.
	equal(t, within(t, 100, func() int64 { return minMergeCost(lists) }), int64(166*(4*3+8*4)))
	equal(t, minMergeCost([][]int{{-1000000000}, {1000000000}}), int64(2000000002))
}
