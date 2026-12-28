package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, canReachCorner(3, 4, [][]int{{2, 1, 1}}), true)
	equal(t, canReachCorner(3, 3, [][]int{{1, 1, 2}}), false)
	equal(t, canReachCorner(3, 3, [][]int{{2, 1, 1}, {1, 2, 1}}), false)
	equal(t, canReachCorner(4, 4, [][]int{{5, 5, 1}}), true)
}

// flood searches a fine lattice inside the rectangle with every radius changed by margin.
func flood(width, height int, circles [][]int, margin float64) bool {
	const step = 0.1
	w, h := width*10-1, height*10-1
	blocked := make([]bool, w*h)
	for i := range blocked {
		x, y := float64(i%w+1)*step, float64(i/w+1)*step
		for _, c := range circles {
			if math.Hypot(x-float64(c[0]), y-float64(c[1])) <= float64(c[2])+margin {
				blocked[i] = true
			}
		}
	}
	if blocked[0] {
		return false
	}
	stack := []int{0}
	blocked[0] = true
	for len(stack) > 0 {
		at := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		if at == w*h-1 {
			return true
		}
		for dy := -1; dy <= 1; dy++ {
			for dx := -1; dx <= 1; dx++ {
				y, x := at/w+dy, at%w+dx
				if y >= 0 && y < h && x >= 0 && x < w && !blocked[y*w+x] {
					blocked[y*w+x] = true
					stack = append(stack, y*w+x)
				}
			}
		}
	}
	return false
}

func TestRandom(t *testing.T) {
	r := newRandom()
	decided := [2]int{}
	for range 2500 {
		width, height := r.between(3, 7), r.between(3, 7)
		circles := make([][]int, r.between(1, 5))
		for i := range circles {
			circles[i] = []int{r.between(1, 10), r.between(1, 10), r.between(1, r.pick(1, 2, 4))}
		}
		// Only judge cases that a small change of the radii cannot flip.
		loose, tight := flood(width, height, circles, -0.15), flood(width, height, circles, 0.15)
		if loose != tight {
			continue
		}
		if loose {
			decided[1]++
		} else {
			decided[0]++
		}
		equal(t, canReachCorner(width, height, circles), loose, width, height, circles)
	}
	ok(t, decided[0] > 300 && decided[1] > 300, decided)
}

func TestLarge(t *testing.T) {
	limit := 1000000000
	diagonal := make([][]int, 1000)
	for i := range diagonal {
		// Tangent neighbours along the falling diagonal, kept off the sides by the first and last one.
		diagonal[i] = []int{1000000*i + 500000, limit - 1000000*i - 500000, 500000}
	}
	equal(t, within(t, 200, func() bool { return canReachCorner(limit, limit, diagonal) }), true)
	for i := range diagonal {
		diagonal[i][2] = 707107
	}
	equal(t, within(t, 200, func() bool { return canReachCorner(limit, limit, diagonal) }), false)
	equal(t, canReachCorner(limit, limit, [][]int{{limit, limit, limit}}), false)
	equal(t, canReachCorner(3, 3, [][]int{{limit, limit, limit}}), true)
}
