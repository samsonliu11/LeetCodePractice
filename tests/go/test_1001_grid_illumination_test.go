package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, gridIllumination(5, [][]int{{0, 0}, {4, 4}}, [][]int{{1, 1}, {1, 0}}), []int{1, 0})
	equal(t, gridIllumination(5, [][]int{{0, 0}, {4, 4}}, [][]int{{1, 1}, {1, 1}}), []int{1, 1})
	equal(t, gridIllumination(5, [][]int{{0, 0}, {0, 4}}, [][]int{{0, 4}, {0, 1}, {1, 4}}), []int{1, 1, 0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n := r.between(1, 7)
		lamps, queries := r.grid(r.between(0, 6), 2, 0, n-1), r.grid(r.between(0, 8), 2, 0, n-1)
		left := clone2(lamps)
		want := make([]int, len(queries))
		for i, q := range queries {
			var kept [][]int
			for _, lamp := range left {
				y, x := max(lamp[0]-q[0], q[0]-lamp[0]), max(lamp[1]-q[1], q[1]-lamp[1])
				if y == 0 || x == 0 || x == y {
					want[i] = 1
				}
				if y > 1 || x > 1 {
					kept = append(kept, lamp)
				}
			}
			left = kept
		}
		equal(t, gridIllumination(n, lamps, queries), want, n, lamps, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n := 1000000000
	lamps := r.grid(20000, 2, 0, n-1)
	queries := clone2(lamps)
	got := within(t, 400, func() []int { return gridIllumination(n, lamps, queries) })
	for _, lit := range got {
		equal(t, lit, 1)
	}
	equal(t, gridIllumination(n, [][]int{{n - 1, n - 1}, {n - 1, n - 1}}, [][]int{{n - 2, n - 2}, {n - 1, n - 1}}), []int{1, 0})
}
