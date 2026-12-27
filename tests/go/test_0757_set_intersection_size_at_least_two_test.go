package solution

import (
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, intersectionSizeTwo([][]int{{1, 3}, {3, 7}, {8, 9}}), 5)
	equal(t, intersectionSizeTwo([][]int{{1, 3}, {1, 4}, {2, 5}, {3, 5}}), 3)
	equal(t, intersectionSizeTwo([][]int{{1, 2}, {2, 3}, {2, 4}, {4, 5}}), 5)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		intervals := make([][]int, r.between(1, 7))
		for i := range intervals {
			start := r.between(0, 7)
			intervals[i] = []int{start, r.between(start+1, 8)}
		}
		want := 9
		for mask := range 1 << 9 {
			valid := true
			for _, x := range intervals {
				valid = valid && bits.OnesCount(uint(mask>>x[0]&(1<<(x[1]-x[0]+1)-1))) >= 2
			}
			if valid {
				want = min(want, bits.OnesCount(uint(mask)))
			}
		}
		equal(t, intersectionSizeTwo(intervals), want, intervals)
	}
}

func TestLarge(t *testing.T) {
	intervals := make([][]int, 3000)
	for i := range intervals {
		intervals[i] = []int{100000000 - 2*i - 1, 100000000 - 2*i}
	}
	equal(t, within(t, 50, func() int { return intersectionSizeTwo(intervals) }), 6000)
}
