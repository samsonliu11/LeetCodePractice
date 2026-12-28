package solution

import (
	"math"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxDotProduct([]int{2, 1, -2, 5}, []int{3, 0, -6}), 18)
	equal(t, maxDotProduct([]int{3, -2}, []int{2, -6, 7}), 21)
	equal(t, maxDotProduct([]int{-1, -1}, []int{1, 1}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		limit := r.pick(3, 1000)
		a, b := r.ints(r.between(1, 6), -limit, limit), r.ints(r.between(1, 6), -limit, limit)
		want := math.MinInt
		for first := 1; first < 1<<len(a); first++ {
			for second := 1; second < 1<<len(b); second++ {
				if bits.OnesCount(uint(first)) != bits.OnesCount(uint(second)) {
					continue
				}
				sum, j := 0, 0
				for i := range a {
					if first>>i&1 == 1 {
						for second>>j&1 == 0 {
							j++
						}
						sum += a[i] * b[j]
						j++
					}
				}
				want = max(want, sum)
			}
		}
		equal(t, maxDotProduct(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	a, b := make([]int, 500), make([]int, 500)
	for i := range a {
		a[i], b[i] = 1000, -1000
	}
	equal(t, within(t, 20, func() int { return maxDotProduct(a, a) }), 500000000)
	equal(t, maxDotProduct(a, b), -1000000)
}
