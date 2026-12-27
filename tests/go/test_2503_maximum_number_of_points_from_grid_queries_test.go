package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxPoints([][]int{{1, 2, 3}, {2, 5, 7}, {3, 5, 1}}, []int{5, 6, 2}), []int{5, 8, 1})
	equal(t, maxPoints([][]int{{5, 2, 1}, {1, 1, 2}}, []int{3}), []int{0})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		rows, cols, top := r.between(2, 6), r.between(2, 6), r.pick(3, 9, 1000000)
		grid, queries := r.grid(rows, cols, 1, top), r.ints(r.between(1, 6), 1, top)
		want := make([]int, len(queries))
		for i, q := range queries {
			seen := map[[2]int]bool{}
			var walk func(x, y int)
			walk = func(x, y int) {
				if x < 0 || y < 0 || x == rows || y == cols || grid[x][y] >= q || seen[[2]int{x, y}] {
					return
				}
				seen[[2]int{x, y}] = true
				walk(x+1, y)
				walk(x-1, y)
				walk(x, y+1)
				walk(x, y-1)
			}
			walk(0, 0)
			want[i] = len(seen)
		}
		equal(t, maxPoints(grid, queries), want, grid, queries)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, size := range [][2]int{{316, 316}, {1000, 100}, {100, 1000}} {
		grid, queries := r.grid(size[0], size[1], 1, 1000000), r.ints(10000, 1, 1000000)
		queries[0] = 1000000
		within(t, 1000, func() []int { return maxPoints(grid, queries) })
	}
}
