package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, maxAlternatingSum([]int{5, 4, 2}, 2), 7)
	equal(t, maxAlternatingSum([]int{3, 5, 4, 2, 4}, 1), 14)
	equal(t, maxAlternatingSum([]int{5}, 1), 5)
	equal(t, maxAlternatingSum([]int{4, 4, 4}, 1), 4)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 5000 {
		n := r.between(1, 11)
		nums, k := r.ints(n, 1, r.pick(2, 5, 100000)), r.between(1, min(n, 4))
		want := 0
		for set := 1; set < 1<<n; set++ {
			valid, sum, last, step := true, 0, -1, 0
			for i := range n {
				if set>>i&1 == 0 {
					continue
				}
				sum += nums[i]
				if last >= 0 {
					next := nums[i] - nums[last]
					// Consecutive steps must be non-zero and change direction.
					if i-last < k || next == 0 || next > 0 && step > 0 || next < 0 && step < 0 {
						valid = false
					}
					step = next
				}
				last = i
			}
			if valid {
				want = max(want, sum)
			}
		}
		equal(t, maxAlternatingSum(nums, k), int64(want), nums, k)
	}
}

func TestLarge(t *testing.T) {
	const n = 100000
	r := newRandom()
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 100000 - i%2
	}
	equal(t, within(t, 200, func() int64 { return maxAlternatingSum(nums, 1) }), 9999950000)
	equal(t, within(t, 200, func() int64 { return maxAlternatingSum(nums, n) }), 100000)
	// Along a strictly increasing run only one step is possible.
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 200, func() int64 { return maxAlternatingSum(nums, 1) }), 199999)
	within(t, 200, func() int64 { return maxAlternatingSum(r.ints(n, 1, 100000), 3) })
}
