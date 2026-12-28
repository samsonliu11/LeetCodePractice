package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxValueOfCoins([][]int{{1, 100, 3}, {7, 8, 9}}, 2), 101)
	equal(t, maxValueOfCoins([][]int{{100}, {100}, {100}, {100}, {100}, {100}, {1, 1, 1, 1, 1, 1, 700}}, 7), 706)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		piles, total := make([][]int, r.between(1, 4)), 0
		for i := range piles {
			piles[i] = r.ints(r.between(1, 4), 1, r.pick(5, 100000))
			total += len(piles[i])
		}
		k := r.between(1, total)
		var take func(pile, left int) int
		take = func(pile, left int) int {
			if left == 0 {
				return 0
			}
			if pile == len(piles) {
				return math.MinInt / 2
			}
			best, sum := take(pile+1, left), 0
			for i := range min(left, len(piles[pile])) {
				sum += piles[pile][i]
				best = max(best, sum+take(pile+1, left-i-1))
			}
			return best
		}
		equal(t, maxValueOfCoins(piles, k), take(0, k), piles, k)
	}
}

func TestLarge(t *testing.T) {
	piles := make([][]int, 1000)
	for i := range piles {
		piles[i] = []int{1, 100000}
	}
	equal(t, within(t, 50, func() int { return maxValueOfCoins(piles, 2000) }), 100001000)
	equal(t, within(t, 50, func() int { return maxValueOfCoins(piles, 1001) }), 500*100001+1)
	single := make([]int, 2000)
	for i := range single {
		single[i] = 100000
	}
	equal(t, within(t, 50, func() int { return maxValueOfCoins([][]int{single}, 2000) }), 200000000)
}
