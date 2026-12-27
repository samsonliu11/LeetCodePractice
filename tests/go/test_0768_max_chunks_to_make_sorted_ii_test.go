package solution

import (
	"math/bits"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxChunksToSorted([]int{5, 4, 3, 2, 1}), 1)
	equal(t, maxChunksToSorted([]int{2, 1, 3, 4, 4}), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		arr, want := r.ints(r.between(1, 9), 0, r.pick(3, 9, 100000000)), 0
		order := slices.Clone(arr)
		slices.Sort(order)
		for mask := range 1 << (len(arr) - 1) {
			trial, start := slices.Clone(arr), 0
			for i := range arr {
				if i == len(arr)-1 || mask>>i&1 == 1 {
					slices.Sort(trial[start : i+1])
					start = i + 1
				}
			}
			if slices.Equal(trial, order) {
				want = max(want, bits.OnesCount(uint(mask))+1)
			}
		}
		equal(t, maxChunksToSorted(arr), want, arr)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, maxChunksToSorted(r.ints(2000, 5, 5)), 2000)
	down := make([]int, 2000)
	for i := range down {
		down[i] = 2000 - i
	}
	equal(t, maxChunksToSorted(down), 1)
}
