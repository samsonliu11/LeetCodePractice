package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, containsNearbyAlmostDuplicate([]int{1, 2, 3, 1}, 3, 0), true)
	equal(t, containsNearbyAlmostDuplicate([]int{1, 5, 9, 1, 5, 9}, 2, 3), false)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	seen := map[bool]int{}
	for round := 0; round < 5000; round++ {
		top := r.pick(20, 100, 1000000000)
		nums := r.ints(r.between(2, 10), -top, top)
		near, close, want := r.between(1, len(nums)), r.between(0, top/10), false
		for i := range nums {
			for j := max(0, i-near); j < i; j++ {
				d := nums[i] - nums[j]
				want = want || max(d, -d) <= close
			}
		}
		seen[want]++
		equal(t, containsNearbyAlmostDuplicate(nums, near, close), want, nums, near, close)
	}
	ok(t, seen[true] > 500 && seen[false] > 500, seen)
}

func TestLarge(t *testing.T) {
	nums := make([]int, 100000)
	for i := range nums {
		nums[i] = -1000000000 + 20000*i
	}
	equal(t, within(t, 100, func() bool { return containsNearbyAlmostDuplicate(nums, 100000, 19999) }), false)
	equal(t, containsNearbyAlmostDuplicate(nums, 1, 20000), true)
	equal(t, containsNearbyAlmostDuplicate([]int{-1000000000, 1000000000}, 2, 1000000000), false)
}
