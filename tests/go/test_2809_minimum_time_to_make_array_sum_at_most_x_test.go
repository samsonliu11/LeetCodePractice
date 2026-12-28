package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumTime([]int{1, 2, 3}, []int{1, 2, 3}, 4), 3)
	equal(t, minimumTime([]int{1, 2, 3}, []int{3, 3, 3}, 4), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1200 {
		n := r.between(1, 4)
		a, b := r.ints(n, 1, 8), r.ints(n, 0, 6)
		x, want := r.between(0, 25), -1
		// Clear any index in each second, for longer than there are indices.
		var play func(values []int, time int)
		play = func(values []int, time int) {
			sum := 0
			for _, v := range values {
				sum += v
			}
			if sum <= x && (want < 0 || time < want) {
				want = time
			}
			if time == n+1 {
				return
			}
			for clear := range values {
				next := slices.Clone(values)
				for i := range next {
					next[i] += b[i]
				}
				next[clear] = 0
				play(next, time+1)
			}
		}
		play(a, 0)
		equal(t, minimumTime(a, b, x), want, a, b, x)
	}
}

func TestLarge(t *testing.T) {
	n := 1000
	a, b := make([]int, n), make([]int, n)
	for i := range n {
		a[i], b[i] = 1000, 1000
	}
	// At time n the leftovers are 0, 1000, ..., 999000.
	equal(t, within(t, 50, func() int { return minimumTime(a, b, 1000000) }), 0)
	equal(t, within(t, 50, func() int { return minimumTime(a, b, 999999) }), -1)
	clear(b)
	equal(t, minimumTime(a, b, 0), n)
}
