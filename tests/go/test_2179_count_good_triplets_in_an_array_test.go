package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, goodTriplets([]int{2, 0, 1, 3}, []int{0, 1, 2, 3}), int64(1))
	equal(t, goodTriplets([]int{4, 0, 1, 3, 2}, []int{4, 1, 0, 2, 3}), int64(4))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		n := r.between(3, 9)
		a, b := r.Perm(n), r.Perm(n)
		want := int64(0)
		for i := range n {
			for j := i + 1; j < n; j++ {
				for k := j + 1; k < n; k++ {
					x, y, z := slices.Index(b, a[i]), slices.Index(b, a[j]), slices.Index(b, a[k])
					if x < y && y < z {
						want++
					}
				}
			}
		}
		equal(t, goodTriplets(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	up := make([]int, n)
	for i := range up {
		up[i] = i
	}
	down := slices.Clone(up)
	slices.Reverse(down)
	equal(t, within(t, 200, func() int64 { return goodTriplets(up, up) }), int64(n)*(n-1)/2*(n-2)/3)
	equal(t, goodTriplets(up, down), int64(0))
}
