package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numOfWays(1), 12)
	equal(t, numOfWays(5000), 30228214)
}

func TestExhaustive(t *testing.T) {
	for n := 1; n <= 5; n++ {
		cells, want := make([]int, 3*n), 0
		var paint func(i int)
		paint = func(i int) {
			if i == len(cells) {
				want++
				return
			}
			for color := range 3 {
				if (i%3 == 0 || cells[i-1] != color) && (i < 3 || cells[i-3] != color) {
					cells[i] = color
					paint(i + 1)
				}
			}
		}
		paint(0)
		equal(t, numOfWays(n), want, n)
	}
}
