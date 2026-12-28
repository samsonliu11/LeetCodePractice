package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minPatches([]int{1, 3}, 6), 1)
	equal(t, minPatches([]int{1, 5, 10}, 20), 2)
	equal(t, minPatches([]int{1, 2, 2}, 5), 0)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		nums, n := sorted(r.ints(r.between(1, 4), 1, 12)), r.between(1, 16)
		// sums is a bitmask of reachable totals; try every multiset of patches.
		var solve func(sums uint64, from, left int) bool
		solve = func(sums uint64, from, left int) bool {
			full := uint64(1)<<(n+1) - 1
			if sums&full == full {
				return true
			}
			for x := from; x <= n && left > 0; x++ {
				if solve(sums|sums<<x, x, left-1) {
					return true
				}
			}
			return false
		}
		sums := uint64(1)
		for _, x := range nums {
			sums |= sums << x
		}
		want := 0
		for !solve(sums, 1, want) {
			want++
		}
		equal(t, minPatches(nums, n), want, nums, n)
	}
}

func TestLarge(t *testing.T) {
	equal(t, minPatches([]int{1}, 1<<31-1), 30)
	equal(t, minPatches([]int{10000}, 1<<31-1), 31)
	ones := make([]int, 1000)
	for i := range ones {
		ones[i] = 1
	}
	equal(t, minPatches(ones, 1000), 0)
	equal(t, minPatches(ones, 1001), 1)
}
