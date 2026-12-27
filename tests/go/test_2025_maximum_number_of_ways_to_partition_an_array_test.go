package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, waysToPartition([]int{2, -1, 2}, 3), 1)
	equal(t, waysToPartition([]int{0, 0, 0}, 1), 2)
	equal(t, waysToPartition([]int{22, 4, -25, -20, -15, 15, -16, 7, 19, -10, 0, -13, -14}, -33), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 3000; round++ {
		top := r.pick(1, 3, 100000)
		nums, k := r.ints(r.between(2, 12), -top, top), r.between(-top, top)
		count := func(a []int) int {
			ways := 0
			for pivot := 1; pivot < len(a); pivot++ {
				difference := 0
				for i, x := range a {
					if i < pivot {
						difference += x
					} else {
						difference -= x
					}
				}
				if difference == 0 {
					ways++
				}
			}
			return ways
		}
		want := count(nums)
		for i := range nums {
			trial := slices.Clone(nums)
			trial[i] = k
			want = max(want, count(trial))
		}
		equal(t, waysToPartition(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 600, func() int { return waysToPartition(r.ints(100000, 0, 0), 1) }), 99999)
	within(t, 600, func() int { return waysToPartition(r.ints(100000, -100000, 100000), 100000) })
}
