package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, totalBeauty([]int{1, 2, 3}), 10)
	equal(t, totalBeauty([]int{4, 6}), 12)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		nums := r.ints(r.between(1, 11), 1, r.pick(6, 40, 70000))
		want := 0
		for mask := 1; mask < 1<<len(nums); mask++ {
			last, divisor := 0, 0
			for i, x := range nums {
				if mask>>i&1 == 0 {
					continue
				}
				if x <= last {
					divisor = 0
					break
				}
				last = x
				for x > 0 {
					divisor, x = x, divisor%x
				}
			}
			want += divisor
		}
		equal(t, totalBeauty(nums), want%1000000007, nums)
	}
}

func TestLarge(t *testing.T) {
	// Increasing multiples of 60 with many divisors.
	nums := make([]int, 10000)
	for i := range nums {
		nums[i] = 60 * (i%1166 + 1)
	}
	within(t, 600, func() int { return totalBeauty(nums) })
	for i := range nums {
		nums[i] = 65520
	}
	equal(t, within(t, 600, func() int { return totalBeauty(nums) }), 655200000)
}
