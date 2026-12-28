package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countTrapezoids([][]int{{-3, 2}, {3, 0}, {2, 3}, {3, 2}, {2, -3}}), 2)
	equal(t, countTrapezoids([][]int{{0, 0}, {1, 0}, {0, 1}, {2, 1}}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	cross := func(a, b, c []int) int { return (b[0]-a[0])*(c[1]-a[1]) - (b[1]-a[1])*(c[0]-a[0]) }
	for range 700 {
		side, scale := r.between(2, 5), r.pick(1, 250)
		var points [][]int
		for _, code := range r.Perm(side * side)[:r.between(4, min(9, side*side))] {
			points = append(points, []int{(code/side - 2) * scale, (code%side - 2) * scale})
		}
		want := 0
		for mask := range 1 << len(points) {
			if bits.OnesCount(uint(mask)) != 4 {
				continue
			}
			var p [][]int
			for i := range points {
				if mask>>i&1 == 1 {
					p = append(p, points[i])
				}
			}
			// At most one cyclic order of four points is convex.
			for _, o := range [][4]int{{0, 1, 2, 3}, {0, 2, 1, 3}, {0, 1, 3, 2}} {
				a, b, c, d := p[o[0]], p[o[1]], p[o[2]], p[o[3]]
				turns := [4]int{cross(a, b, c), cross(b, c, d), cross(c, d, a), cross(d, a, b)}
				convex := turns[0] != 0
				for _, x := range turns {
					convex = convex && x != 0 && x > 0 == (turns[0] > 0)
				}
				parallel := func(a, b, c, d []int) bool {
					return (b[0]-a[0])*(d[1]-c[1]) == (b[1]-a[1])*(d[0]-c[0])
				}
				if convex && (parallel(a, b, c, d) || parallel(b, c, d, a)) {
					want++
				}
			}
		}
		equal(t, countTrapezoids(points), want, points)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	var points, rows [][]int
	for i, code := range r.Perm(2001 * 2001)[:500] {
		points = append(points, []int{code/2001 - 1000, code%2001 - 1000})
		rows = append(rows, []int{i / 2, i % 2 * 1000})
	}
	within(t, 400, func() int { return countTrapezoids(points) })
	// Every choice of two points per row is a trapezoid.
	equal(t, within(t, 400, func() int { return countTrapezoids(rows) }), 31125*31125)
}
