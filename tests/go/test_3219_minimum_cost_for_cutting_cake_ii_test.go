package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumCost(3, 2, []int{1, 3}, []int{5}), int64(13))
	equal(t, minimumCost(2, 2, []int{7}, []int{4}), int64(15))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		m, n := r.between(1, 5), r.between(1, 5)
		rows, cols := r.ints(m-1, 1, 9), r.ints(n-1, 1, 9)
		memo := map[[4]int]int{}
		var cut func(top, bottom, left, right int) int
		cut = func(top, bottom, left, right int) int {
			if bottom-top == 1 && right-left == 1 {
				return 0
			}
			key := [4]int{top, bottom, left, right}
			if known, found := memo[key]; found {
				return known
			}
			best := math.MaxInt
			for i := top + 1; i < bottom; i++ {
				best = min(best, rows[i-1]+cut(top, i, left, right)+cut(i, bottom, left, right))
			}
			for j := left + 1; j < right; j++ {
				best = min(best, cols[j-1]+cut(top, bottom, left, j)+cut(top, bottom, j, right))
			}
			memo[key] = best
			return best
		}
		equal(t, minimumCost(m, n, rows, cols), int64(cut(0, m, 0, n)), rows, cols)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	cuts := make([]int, n-1)
	for i := range cuts {
		cuts[i] = 1000
	}
	equal(t, within(t, 100, func() int64 { return minimumCost(n, n, cuts, cuts) }), int64(n*n-1)*1000)
	equal(t, minimumCost(1, 1, nil, nil), int64(0))
}
