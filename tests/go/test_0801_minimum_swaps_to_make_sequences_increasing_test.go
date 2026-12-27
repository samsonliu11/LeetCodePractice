package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minSwap([]int{1, 3, 5, 4}, []int{1, 2, 3, 7}), 1)
	equal(t, minSwap([]int{0, 3, 5, 8, 9}, []int{2, 1, 4, 6, 9}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		n := r.between(2, 10)
		a, b := r.ints(n, 0, 1), r.ints(n, 0, 1)
		for i := 1; i < n; i++ {
			a[i], b[i] = a[i-1]+r.between(1, 3), b[i-1]+r.between(1, 3)
		}
		for i := range n {
			if r.Intn(2) == 0 {
				a[i], b[i] = b[i], a[i]
			}
		}
		want := n
		for mask := range 1 << n {
			valid := true
			for i := 1; i < n; i++ {
				x, y := a[i-1], b[i-1]
				if mask>>(i-1)&1 == 1 {
					x, y = y, x
				}
				u, v := a[i], b[i]
				if mask>>i&1 == 1 {
					u, v = v, u
				}
				valid = valid && x < u && y < v
			}
			if valid {
				want = min(want, bits.OnesCount(uint(mask)))
			}
		}
		equal(t, minSwap(a, b), want, a, b)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	a, b := make([]int, n), make([]int, n)
	for i := range a {
		a[i], b[i] = i, i+n
		if i%2 == 1 {
			a[i], b[i] = b[i], a[i]
		}
	}
	equal(t, within(t, 50, func() int { return minSwap(a, b) }), n/2)
}
