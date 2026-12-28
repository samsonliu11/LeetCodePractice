package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, trap([]int{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}), 6)
	equal(t, trap([]int{4, 2, 0, 3, 2, 5}), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		height, want := r.ints(r.between(1, 12), 0, r.between(1, 9)), 0
		for i, h := range height {
			want += min(slices.Max(height[:i+1]), slices.Max(height[i:])) - h
		}
		equal(t, trap(height), want, height)
	}
}

func TestLarge(t *testing.T) {
	height := make([]int, 20000)
	height[0], height[19999] = 100000, 100000
	equal(t, within(t, 5, func() int { return trap(height) }), 19998*100000)
	equal(t, trap(rising(0, 20000)), 0)
	equal(t, trap([]int{5}), 0)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
