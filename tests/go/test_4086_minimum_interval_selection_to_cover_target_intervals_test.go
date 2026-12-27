package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minSelection([][]int{{1, 4}, {1, 7}, {3, 9}, {5, 10}, {10, 15}}, [][]int{{1, 3}, {2, 5}, {7, 8}, {10, 13}, {11, 15}, {12, 13}}), 3)
	equal(t, minSelection([][]int{{4, 6}, {1, 4}, {2, 5}}, [][]int{{3, 4}, {2, 5}, {6, 7}}), -1)
	equal(t, minSelection([][]int{{1, 2}, {3, 4}}, [][]int{{1, 4}}), -1)
}

func randomIntervals(r random, count, top, width int) [][]int {
	intervals := make([][]int, count)
	for i := range intervals {
		start := r.between(1, top)
		intervals[i] = []int{start, min(top, start+r.between(0, width))}
	}
	return intervals
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		available, targets := randomIntervals(r, r.between(1, 8), 10, 5), randomIntervals(r, r.between(1, 4), 10, 4)
		// Integers and midpoints represent all real points; bit 2x stands for x.
		cover := func(interval []int) int { return 1<<(2*interval[1]+1) - 1<<(2*interval[0]) }
		needed, want := 0, -1
		for _, interval := range targets {
			needed |= cover(interval)
		}
		for mask := range 1 << len(available) {
			covered := 0
			for i, interval := range available {
				if mask>>i&1 == 1 {
					covered |= cover(interval)
				}
			}
			if size := bits.OnesCount(uint(mask)); needed&^covered == 0 && (want < 0 || size < want) {
				want = size
			}
		}
		equal(t, minSelection(available, targets), want, available, targets)
	}
}

func TestLarge(t *testing.T) {
	const n = 50000
	units := make([][]int, n)
	for i := range units {
		units[i] = []int{i + 1, i + 2}
	}
	equal(t, within(t, 100, func() int { return minSelection(units, [][]int{{1, n + 1}}) }), n)
	r := newRandom()
	available, targets := randomIntervals(r, n, 100000, 50), randomIntervals(r, n, 100000, 3)
	within(t, 100, func() int { return minSelection(available, targets) })
}
