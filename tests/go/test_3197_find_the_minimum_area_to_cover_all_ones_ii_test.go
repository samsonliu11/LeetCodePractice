package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumSum([][]int{{1, 0, 1}, {1, 1, 1}}), 5)
	equal(t, minimumSum([][]int{{1, 0, 1, 0}, {0, 1, 0, 1}}), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 250 {
		m, n := r.between(1, 4), r.between(1, 4)
		grid := r.grid(m, n, 0, 1)
		ones, count := 0, 0
		for i := range m * n {
			if grid[i/n][i%n] == 1 {
				ones |= 1 << i
				count++
			}
		}
		if count < 3 {
			continue
		}
		var boxes []int
		for a := range m * n {
			for b := range m * n {
				if a/n <= b/n && a%n <= b%n {
					mask := 0
					for i := range m * n {
						if a/n <= i/n && i/n <= b/n && a%n <= i%n && i%n <= b%n {
							mask |= 1 << i
						}
					}
					boxes = append(boxes, mask)
				}
			}
		}
		want := m * n
		for i, a := range boxes {
			for j, b := range boxes[:i] {
				if a&b != 0 {
					continue
				}
				for _, c := range boxes[:j] {
					if (a|b)&c == 0 && ones&^(a|b|c) == 0 {
						want = min(want, bits.OnesCount(uint(a|b|c)))
					}
				}
			}
		}
		equal(t, minimumSum(grid), want, grid)
	}
}

func TestLarge(t *testing.T) {
	grid := make([][]int, 30)
	for i := range grid {
		grid[i] = make([]int, 30)
		for j := range grid[i] {
			grid[i][j] = 1
		}
	}
	equal(t, within(t, 400, func() int { return minimumSum(grid) }), 900)
	for i := range grid {
		clear(grid[i])
	}
	grid[0][0], grid[29][29], grid[0][29] = 1, 1, 1
	equal(t, within(t, 400, func() int { return minimumSum(grid) }), 3)
}
