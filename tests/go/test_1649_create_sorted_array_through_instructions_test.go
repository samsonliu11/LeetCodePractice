package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, createSortedArray([]int{1, 5, 6, 2}), 1)
	equal(t, createSortedArray([]int{1, 2, 3, 6, 5, 4}), 3)
	equal(t, createSortedArray([]int{1, 3, 3, 3, 2, 4, 2, 1, 2}), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		nums, want := r.ints(r.between(1, 15), 1, r.pick(2, 9, 100000)), 0
		for i, x := range nums {
			less, greater := 0, 0
			for _, y := range nums[:i] {
				if y < x {
					less++
				} else if y > x {
					greater++
				}
			}
			want += min(less, greater)
		}
		equal(t, createSortedArray(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = i/2 + 1
		if i%2 == 1 {
			nums[i] = n - i/2
		}
	}
	// Values close in from both ends, so half of the earlier ones lie on each side.
	equal(t, within(t, 200, func() int { return createSortedArray(nums) }), (49999*50000/2+50000*49999/2)%1_000_000_007)
}
