package solution

import (
	"math/bits"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumWeight([][]int{{1, 3, 2}, {4, 5, 2}, {1, 5, 5}, {6, 9, 3}, {6, 7, 1}, {8, 9, 1}}), []int{2, 3})
	equal(t, maximumWeight([][]int{{5, 8, 1}, {6, 7, 7}, {4, 7, 3}, {9, 10, 6}, {7, 8, 2}, {11, 14, 3}, {3, 5, 5}}), []int{1, 3, 5, 6})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 9)
		intervals := make([][]int, n)
		for i := range intervals {
			l := r.between(1, 14)
			intervals[i] = []int{l, r.between(l, min(14, l+4)), r.between(1, r.pick(1, 3, 1000000000))}
		}
		var want []int
		heaviest := 0
		for mask := 1; mask < 1<<n; mask++ {
			var ids []int
			weight, valid := 0, bits.OnesCount(uint(mask)) <= 4
			for i, a := range intervals {
				if mask>>i&1 == 0 {
					continue
				}
				for _, j := range ids {
					valid = valid && (a[1] < intervals[j][0] || intervals[j][1] < a[0])
				}
				ids = append(ids, i)
				weight += a[2]
			}
			if valid && (weight > heaviest || weight == heaviest && slices.Compare(ids, want) < 0) {
				heaviest, want = weight, ids
			}
		}
		equal(t, maximumWeight(intervals), want, intervals)
	}
}

func TestLarge(t *testing.T) {
	n := 50000
	intervals := make([][]int, n)
	for i := range intervals {
		intervals[i] = []int{n - i, n - i, 1000000000}
	}
	equal(t, within(t, 150, func() []int { return maximumWeight(intervals) }), []int{0, 1, 2, 3})
	for i := range intervals {
		intervals[i] = []int{1, 1000000000, 5}
	}
	equal(t, within(t, 150, func() []int { return maximumWeight(intervals) }), []int{0})
}
