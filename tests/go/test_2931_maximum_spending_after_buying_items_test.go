package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxSpending([][]int{{8, 5, 2}, {6, 4, 1}, {9, 7, 3}}), int64(285))
	equal(t, maxSpending([][]int{{10, 8, 6, 4, 2}, {9, 7, 5, 3, 2}}), int64(386))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 500; round++ {
		values := r.grid(r.between(1, 3), r.between(1, 3), 1, r.pick(4, 1000000))
		for _, row := range values {
			slices.Sort(row)
			slices.Reverse(row)
		}
		left := make([]int, len(values))
		for i := range left {
			left[i] = len(values[0])
		}
		var buy func(day int) int
		buy = func(day int) int {
			best := 0
			for i, row := range values {
				if left[i] > 0 {
					left[i]--
					best = max(best, row[left[i]]*day+buy(day+1))
					left[i]++
				}
			}
			return best
		}
		equal(t, maxSpending(values), int64(buy(1)), values)
	}
}

func TestLarge(t *testing.T) {
	values := newRandom().grid(10, 10000, 1000000, 1000000)
	equal(t, within(t, 200, func() int64 { return maxSpending(values) }), int64(100000*100001/2*1000000))
}
