package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxProduct([]int{1, 2, 3}, 2, 10), 6)
	equal(t, maxProduct([]int{0, 2, 3}, -5, 12), -1)
	equal(t, maxProduct([]int{2, 2, 3, 3}, 0, 9), 9)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		nums := r.ints(r.between(1, 10), 0, r.pick(3, 12))
		k, limit, want := r.between(-15, 15), r.pick(1, 3, 20, 300, 5000), -1
		for mask := 1; mask < 1<<len(nums); mask++ {
			sum, product, sign := 0, 1, 1
			for i, x := range nums {
				if mask>>i&1 == 1 {
					sum += sign * x
					product *= x
					sign = -sign
				}
			}
			if sum == k && product <= limit {
				want = max(want, product)
			}
		}
		equal(t, maxProduct(nums, k, limit), want, nums, k, limit)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 150)
	for i := range nums {
		nums[i] = i%12 + 1
	}
	within(t, 100, func() int { return maxProduct(nums, 1, 5000) })
	for i := range nums {
		nums[i] = 12 * (1 - i%2)
	}
	equal(t, within(t, 100, func() int { return maxProduct(nums, 900, 5000) }), 0)
	for i := range nums {
		nums[i] = 12
	}
	equal(t, maxProduct(nums, 12, 5000), 1728)
	equal(t, maxProduct(nums, 100000, 5000), -1)
	equal(t, maxProduct([]int{12, 0}, 12, 1), 0)
}
