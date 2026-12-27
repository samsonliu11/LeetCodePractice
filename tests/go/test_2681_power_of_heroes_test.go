package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, sumOfPower([]int{2, 1, 4}), 141)
	equal(t, sumOfPower([]int{1, 1, 1}), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1000; round++ {
		nums, want := r.ints(r.between(1, 10), 1, r.pick(5, 1000000000)), 0
		for mask := 1; mask < 1<<len(nums); mask++ {
			low, high := 1<<30, 0
			for i, x := range nums {
				if mask>>i&1 == 1 {
					low, high = min(low, x), max(high, x)
				}
			}
			want = (want + high*high%1_000_000_007*low) % 1_000_000_007
		}
		kept := slices.Clone(nums)
		equal(t, sumOfPower(nums), want, nums)
		equal(t, nums, kept)
	}
}

func TestLarge(t *testing.T) {
	power := 1
	for range 100000 {
		power = power * 2 % 1_000_000_007
	}
	equal(t, within(t, 100, func() int { return sumOfPower(newRandom().ints(100000, 1, 1)) }), power-1)
}
