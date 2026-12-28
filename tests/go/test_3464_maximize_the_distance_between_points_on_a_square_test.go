package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxDistance(2, [][]int{{0, 2}, {2, 0}, {2, 2}, {0, 0}}, 4), 2)
	equal(t, maxDistance(2, [][]int{{0, 0}, {1, 2}, {2, 0}, {2, 2}, {2, 1}}, 4), 1)
	equal(t, maxDistance(2, [][]int{{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 0}, {2, 2}, {2, 1}}, 5), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		side := r.between(1, 6)
		var border [][]int
		for x := range side + 1 {
			for y := range side + 1 {
				if x == 0 || y == 0 || x == side || y == side {
					border = append(border, []int{x, y})
				}
			}
		}
		r.Shuffle(len(border), func(i, j int) { border[i], border[j] = border[j], border[i] })
		points := border[:r.between(4, min(11, len(border)))]
		k := r.between(4, len(points))
		want := 0
		for mask := range 1 << len(points) {
			if bits.OnesCount(uint(mask)) != k {
				continue
			}
			nearest := 4 * side
			for i, a := range points {
				for j, b := range points[:i] {
					if mask>>i&1 == 1 && mask>>j&1 == 1 {
						nearest = min(nearest, max(a[0]-b[0], b[0]-a[0])+max(a[1]-b[1], b[1]-a[1]))
					}
				}
			}
			want = max(want, nearest)
		}
		equal(t, maxDistance(side, points, k), want, side, points, k)
	}
}

func TestLarge(t *testing.T) {
	side := 1000000000
	var points [][]int
	for i := range 3750 {
		a := side / 3750 * i
		points = append(points, []int{0, a}, []int{a, side}, []int{side, side - a}, []int{side - a, 0})
	}
	equal(t, within(t, 300, func() int { return maxDistance(side, points, 4) }), side)
	ok(t, within(t, 300, func() int { return maxDistance(side, points, 25) }) > side/7)
	points = points[:0]
	for i := range 15000 {
		points = append(points, []int{0, i})
	}
	equal(t, within(t, 300, func() int { return maxDistance(side, points, 25) }), 624)
}
