package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, earliestFullBloom([]int{1, 4, 3}, []int{2, 3, 1}), 9)
	equal(t, earliestFullBloom([]int{1, 2, 3, 2}, []int{2, 1, 2, 1}), 9)
	equal(t, earliestFullBloom([]int{1}, []int{1}), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 500 {
		n := r.between(1, 6)
		plant, grow := r.ints(n, 1, 9), r.ints(n, 1, 20)
		order := make([]int, n)
		for i := range order {
			order[i] = i
		}
		want := math.MaxInt
		permute(order, func(order []int) {
			day, last := 0, 0
			for _, i := range order {
				day += plant[i]
				last = max(last, day+grow[i])
			}
			want = min(want, last)
		})
		equal(t, earliestFullBloom(plant, grow), want, plant, grow)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	plant, grow := make([]int, n), make([]int, n)
	for i := range n {
		plant[i], grow[i] = 10000, i%10000+1
	}
	equal(t, within(t, 150, func() int { return earliestFullBloom(plant, grow) }), 1000000001)
}
