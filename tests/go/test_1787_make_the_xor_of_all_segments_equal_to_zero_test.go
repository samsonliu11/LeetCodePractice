package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minChanges([]int{1, 2, 0, 3, 0}, 1), 3)
	equal(t, minChanges([]int{3, 4, 5, 2, 1, 7, 3, 4, 7}, 3), 3)
	equal(t, minChanges([]int{1, 2, 4, 1, 2, 5, 1, 2, 6}, 3), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		nums := r.ints(r.between(1, 6), 0, 3)
		k := r.between(1, len(nums))
		want := len(nums)
		// Values above the present bits never help, so arrays over 0..3 suffice.
		for code := range 1 << (2 * len(nums)) {
			changed, valid := 0, true
			trial := make([]int, len(nums))
			for i := range nums {
				trial[i] = code >> (2 * i) & 3
				if trial[i] != nums[i] {
					changed++
				}
			}
			for i := 0; i+k <= len(nums); i++ {
				xor := 0
				for _, x := range trial[i : i+k] {
					xor ^= x
				}
				valid = valid && xor == 0
			}
			if valid {
				want = min(want, changed)
			}
		}
		equal(t, minChanges(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	for _, k := range []int{1, 2, 44, 1000, 2000} {
		nums := r.ints(2000, 0, 1023)
		within(t, 200, func() int { return minChanges(nums, k) })
	}
	nums := r.ints(2000, 1023, 1023)
	equal(t, minChanges(nums, 2), 0)
	equal(t, minChanges(nums, 1), 2000)
	equal(t, minChanges(nums, 2000), 0)
	equal(t, minChanges(nums[:1999], 1999), 1)
}
