package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, colorTheGrid(1, 1), 3)
	equal(t, colorTheGrid(1, 2), 6)
	equal(t, colorTheGrid(5, 5), 580986)
}

func paint(m, n, cell int, colors []int) int {
	if cell == m*n {
		return 1
	}
	total := 0
	for color := range 3 {
		if cell%m > 0 && colors[cell-1] == color || cell >= m && colors[cell-m] == color {
			continue
		}
		colors[cell] = color
		total += paint(m, n, cell+1, colors)
	}
	return total
}

func TestSmall(t *testing.T) {
	for m := 1; m <= 5; m++ {
		for n := 1; m*n <= 15; n++ {
			equal(t, colorTheGrid(m, n), paint(m, n, 0, make([]int, m*n)), m, n)
		}
	}
}

func TestLarge(t *testing.T) {
	want := 3
	for range 999 {
		want = want * 2 % 1000000007
	}
	equal(t, colorTheGrid(1, 1000), want)
	want = 6
	for range 999 {
		want = want * 3 % 1000000007
	}
	equal(t, colorTheGrid(2, 1000), want)
	equal(t, within(t, 100, func() int { return colorTheGrid(5, 1000) }), 408208448)
}
