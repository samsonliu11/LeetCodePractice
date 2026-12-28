package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, longestObstacleCourseAtEachPosition([]int{1, 2, 3, 2}), []int{1, 2, 3, 3})
	equal(t, longestObstacleCourseAtEachPosition([]int{2, 2, 1}), []int{1, 2, 1})
	equal(t, longestObstacleCourseAtEachPosition([]int{3, 1, 5, 6, 4, 2}), []int{1, 1, 2, 3, 2, 2})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		obstacles := r.ints(r.between(1, 14), 1, r.between(1, 12))
		want := make([]int, len(obstacles))
		for i, x := range obstacles {
			for j, y := range obstacles[:i] {
				if y <= x {
					want[i] = max(want[i], want[j])
				}
			}
			want[i]++
		}
		equal(t, longestObstacleCourseAtEachPosition(obstacles), want, obstacles)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	obstacles := make([]int, n)
	for i := range obstacles {
		obstacles[i] = 10000000
	}
	want := rising(1, n)
	equal(t, within(t, 50, func() []int { return longestObstacleCourseAtEachPosition(obstacles) }), want)
	equal(t, within(t, 50, func() []int { return longestObstacleCourseAtEachPosition(want) }), want)
	slices.Reverse(want)
	equal(t, slices.Max(longestObstacleCourseAtEachPosition(want)), 1)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
