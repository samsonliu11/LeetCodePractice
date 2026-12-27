package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minDays([][]int{{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}}), 2)
	equal(t, minDays([][]int{{1, 1}}), 2)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[int]int{}
	for round := 0; round < 1200; round++ {
		rows, cols := r.between(1, 4), r.between(1, 4)
		land, grid := 0, r.grid(rows, cols, 0, 1)
		for cell := range rows * cols {
			if r.Intn(3) == 0 {
				grid[cell/cols][cell%cols] = 1
			}
			land |= grid[cell/cols][cell%cols] << cell
		}
		disconnected := func(mask int) bool {
			reached := mask & -mask
			for range rows * cols {
				for cell := range rows * cols {
					if reached>>cell&1 == 0 {
						continue
					}
					if cell%cols > 0 {
						reached |= 1 << (cell - 1) & mask
					}
					if cell%cols < cols-1 {
						reached |= 1 << (cell + 1) & mask
					}
					reached |= (1<<(cell+cols) | 1<<cell>>cols) & mask
				}
			}
			return mask == 0 || reached != mask
		}
		want := 99
		for sub := land; ; sub = (sub - 1) & land {
			if days := bits.OnesCount(uint(land &^ sub)); days < want && disconnected(sub) {
				want = days
			}
			if sub == 0 {
				break
			}
		}
		seen[want]++
		kept := clone2(grid)
		equal(t, minDays(grid), want, grid)
		equal(t, grid, kept)
	}
	ok(t, min(seen[0], seen[1], seen[2]) > 50, seen)
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 500, func() int { return minDays(newRandom().grid(30, 30, 1, 1)) }), 2)
}
