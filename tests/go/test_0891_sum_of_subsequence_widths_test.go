package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, sumSubseqWidths([]int{2, 1, 3}), 6)
	equal(t, sumSubseqWidths([]int{2}), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		nums, want := r.ints(r.between(1, 10), 1, r.pick(5, 100000)), 0
		for mask := 1; mask < 1<<len(nums); mask++ {
			low, high := 1<<30, 0
			for i, x := range nums {
				if mask>>i&1 == 1 {
					low, high = min(low, x), max(high, x)
				}
			}
			want += high - low
		}
		kept := slices.Clone(nums)
		equal(t, sumSubseqWidths(nums), want, nums)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	equal(t, within(t, 100, func() int { return sumSubseqWidths(r.ints(100000, 7, 7)) }), 0)
	within(t, 100, func() int { return sumSubseqWidths(r.ints(100000, 1, 100000)) })
}
