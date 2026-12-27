package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumPairRemoval([]int{5, 2, 3, 1}), 2)
	equal(t, minimumPairRemoval([]int{1, 2, 2}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 4000; round++ {
		top := r.pick(2, 6, 1000000000)
		nums := r.ints(r.between(1, 14), -top, top)
		a, want := slices.Clone(nums), 0
		for ; !slices.IsSorted(a); want++ {
			at := 0
			for i := range len(a) - 1 {
				if a[i]+a[i+1] < a[at]+a[at+1] {
					at = i
				}
			}
			a[at] += a[at+1]
			a = slices.Delete(a, at+1, at+2)
		}
		equal(t, minimumPairRemoval(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	falling, rising := make([]int, n), make([]int, n)
	for i := range falling {
		falling[i], rising[i] = 1000000000-i, i
	}
	equal(t, within(t, 1000, func() int { return minimumPairRemoval(rising) }), 0)
	within(t, 1000, func() int { return minimumPairRemoval(falling) })
	mixed := r.ints(n, -1000000000, 1000000000)
	within(t, 1000, func() int { return minimumPairRemoval(mixed) })
}
