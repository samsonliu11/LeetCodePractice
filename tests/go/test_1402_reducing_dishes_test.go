package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxSatisfaction([]int{-1, -8, 0, 5, -7}), 14)
	equal(t, maxSatisfaction([]int{4, 3, 2}), 20)
	equal(t, maxSatisfaction([]int{-1, -4, -5}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		dishes := r.ints(r.between(1, 6), -r.pick(3, 10, 1000), r.pick(3, 1000))
		want := 0
		permute(slices.Clone(dishes), func(order []int) {
			// Any selection is a prefix of some order.
			sum := 0
			for i, x := range order {
				sum += (i + 1) * x
				want = max(want, sum)
			}
		})
		equal(t, maxSatisfaction(dishes), want, dishes)
	}
}

func TestLarge(t *testing.T) {
	dishes := make([]int, 500)
	for i := range dishes {
		dishes[i] = 1000
	}
	equal(t, maxSatisfaction(dishes), 125250000)
	for i := range dishes {
		dishes[i] = -1000
	}
	equal(t, maxSatisfaction(dishes), 0)
}
