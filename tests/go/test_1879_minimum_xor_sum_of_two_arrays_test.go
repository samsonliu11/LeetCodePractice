package solution

import (
	"math"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumXORSum([]int{1, 2}, []int{2, 3}), 2)
	equal(t, minimumXORSum([]int{1, 0, 3}, []int{5, 3, 4}), 8)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n, limit := r.between(1, 6), r.pick(1, 7, 100, 10000000)
		a, b := r.ints(n, 0, limit), r.ints(n, 0, limit)
		want := math.MaxInt
		permute(slices.Clone(b), func(order []int) {
			sum := 0
			for i, x := range order {
				sum += a[i] ^ x
			}
			want = min(want, sum)
		})
		equal(t, minimumXORSum(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for range 20 {
		a := r.ints(14, 0, 10000000)
		b := slices.Clone(a)
		r.Shuffle(14, func(i, j int) { b[i], b[j] = b[j], b[i] })
		equal(t, within(t, 200, func() int { return minimumXORSum(a, b) }), 0)
		for i := range b {
			b[i], a[i] = 0, 10000000
		}
		equal(t, minimumXORSum(a, b), 140000000)
	}
}
