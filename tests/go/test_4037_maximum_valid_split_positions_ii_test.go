package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxValidSplits([]int{10, 30, 15, 10}), 2)
	equal(t, maxValidSplits([]int{2, 10, 14}), 1)
	equal(t, maxValidSplits([]int{2, 4}), 0)
	equal(t, maxValidSplits([]int{7, 7}), 1)
	equal(t, maxValidSplits([]int{6, 1, 6, 6}), 2)
}

func count(nums []int) int {
	gcd := func(items []int) int {
		for d := slices.Min(items); ; d-- {
			if !slices.ContainsFunc(items, func(x int) bool { return x%d != 0 }) {
				return d
			}
		}
	}
	valid := 0
	for i := 1; i < len(nums); i++ {
		if gcd(nums[:i]) == gcd(nums[i:]) {
			valid++
		}
	}
	return valid
}

func TestRandom(t *testing.T) {
	r := newRandom()
	improved := 0
	for range 6000 {
		n := r.between(2, 10)
		nums := make([]int, n)
		for i := range nums {
			nums[i] = []int{r.pick(1, 2, 3, 4, 6, 12), r.pick(4, 6, 8, 12, 24), r.between(1, 30)}[r.Intn(3)]
		}
		whole := count(nums)
		want := whole
		for i := range nums {
			want = max(want, count(slices.Delete(slices.Clone(nums), i, i+1)))
		}
		if want > whole {
			improved++
		}
		equal(t, maxValidSplits(nums), want, nums)
	}
	ok(t, improved > 1000, improved)
}

func TestLarge(t *testing.T) {
	const n = 100000
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1 << 29
	}
	equal(t, within(t, 600, func() int { return maxValidSplits(nums) }), n-1)
	// Both ends shed one factor of two per element, so every one of them is a candidate.
	for i := range 30 {
		nums[i], nums[n-1-i] = 1<<(29-i), 1<<(29-i)
	}
	equal(t, within(t, 600, func() int { return maxValidSplits(nums) }), n-2*30+1)
	// The gcd only falls to one in the middle, so each candidate needs long scans.
	for i := range nums {
		nums[i] = 1 << 29
	}
	for i := range 14 {
		nums[i], nums[n-1-i] = 1<<(29-i), 1<<(29-i)
	}
	nums[n/2] = 1
	equal(t, within(t, 600, func() int { return maxValidSplits(nums) }), n-1-2*14+1)
	// Neighbouring Fibonacci numbers need the longest gcd computations.
	for i := range nums {
		nums[i] = []int{433494437, 701408733}[i%2]
	}
	equal(t, within(t, 600, func() int { return maxValidSplits(nums) }), n-3)
}
