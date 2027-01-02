package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minimumValueSum([]int{1, 4, 3, 3, 2}, []int{0, 3, 3, 2}), 12)
	equal(t, minimumValueSum([]int{2, 3, 5, 7, 7, 7, 5}, []int{0, 7, 5}), 17)
	equal(t, minimumValueSum([]int{1, 2, 3, 4}, []int{2}), -1)
	equal(t, minimumValueSum([]int{99999}, []int{99999}), 99999)
	equal(t, minimumValueSum([]int{1}, []int{0}), -1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	divided := 0
	for range 6000 {
		n := r.between(1, 11)
		m := r.between(1, min(n, 5))
		nums := r.ints(n, 1, r.pick(3, 7, 99999))
		if r.Intn(2) == 0 {
			for i := range nums {
				nums[i] |= 65536 + 1024
			}
		}
		for i := range nums {
			nums[i] = min(nums[i], 99999)
		}
		// Targets come from a real division, and are sometimes disturbed.
		cuts := append(sorted(r.Perm(n - 1)[:m-1]), n-1)
		targets, begin := make([]int, m), 0
		for j, end := range cuts {
			targets[j] = nums[begin]
			for ; begin <= end; begin++ {
				targets[j] &= nums[begin]
			}
		}
		if r.Intn(4) == 0 {
			targets[r.Intn(m)] = r.Intn(8)
		}
		var divide func(from, j int) int
		divide = func(from, j int) int {
			if j == m {
				if from == n {
					return 0
				}
				return -1
			}
			best, all := -1, 1<<17-1
			for end := from; end < n; end++ {
				if all &= nums[end]; all == targets[j] {
					if rest := divide(end+1, j+1); rest >= 0 && (best < 0 || nums[end]+rest < best) {
						best = nums[end] + rest
					}
				}
			}
			return best
		}
		want := divide(0, 0)
		if want >= 0 {
			divided++
		}
		equal(t, minimumValueSum(nums, targets), want, nums, targets)
	}
	ok(t, divided > 3000 && divided < 5900, divided)
}

func TestLarge(t *testing.T) {
	r := newRandom()
	const n = 10000
	same := r.ints(n, 99999, 99999)
	targets := r.ints(10, 99999, 99999)
	equal(t, within(t, 100, func() int { return minimumValueSum(same, targets) }), 999990)
	// Alternating bits make every longer subarray AND to zero.
	mixed := make([]int, n)
	for i := range mixed {
		mixed[i] = 1 << (i % 17)
	}
	mixed[n-1] = 1
	equal(t, within(t, 100, func() int { return minimumValueSum(mixed, make([]int, 10)) }), 10)
	equal(t, within(t, 100, func() int { return minimumValueSum(mixed, targets) }), -1)
	within(t, 100, func() int { return minimumValueSum(r.ints(n, 1, 99999), make([]int, 10)) })
}
