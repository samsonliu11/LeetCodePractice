package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, numberOfPaths([][]int{{5, 2, 4}, {3, 0, 5}, {0, 7, 2}}, 3), 2)
	equal(t, numberOfPaths([][]int{{0, 0}}, 5), 1)
	equal(t, numberOfPaths([][]int{{7, 3, 4, 9}, {2, 3, 6, 2}, {2, 3, 7, 0}}, 1), 10)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m, n, k := r.between(1, 6), r.between(1, 6), r.between(1, 9)
		grid := r.grid(m, n, 0, 100)
		want := 0
		var walk func(y, x, sum int)
		walk = func(y, x, sum int) {
			if y == m || x == n {
				return
			}
			sum += grid[y][x]
			if y == m-1 && x == n-1 && sum%k == 0 {
				want++
			}
			walk(y+1, x, sum)
			walk(y, x+1, sum)
		}
		walk(0, 0, 0)
		equal(t, numberOfPaths(grid, k), want, grid, k)
	}
}

func TestLarge(t *testing.T) {
	wide, tall := [][]int{make([]int, 50000)}, make([][]int, 50000)
	for i := range tall {
		tall[i] = []int{100}
	}
	equal(t, within(t, 150, func() int { return numberOfPaths(wide, 50) }), 1)
	equal(t, within(t, 150, func() int { return numberOfPaths(tall, 49) }), 0)
	r := newRandom()
	square := r.grid(223, 224, 0, 100)
	within(t, 150, func() int { return numberOfPaths(square, 50) })
	narrow := make([][]int, 2)
	for i := range narrow {
		narrow[i] = make([]int, 25000)
	}
	equal(t, numberOfPaths(narrow, 50), 25000)
}
