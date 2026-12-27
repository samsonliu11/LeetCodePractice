package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, sumCounts([]int{1, 2, 1}), 15)
	equal(t, sumCounts([]int{2, 2}), 3)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 2000; round++ {
		nums, want := r.ints(r.between(1, 14), 1, r.pick(2, 5, 100000)), 0
		for i := range nums {
			seen := map[int]bool{}
			for _, x := range nums[i:] {
				seen[x] = true
				want += len(seen) * len(seen)
			}
		}
		equal(t, sumCounts(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const n, mod = 100000, 1_000_000_007
	unique, want := make([]int, n), 0
	for i := range unique {
		unique[i] = i + 1
		want = (want + (i+1)*(i+1)%mod*(n-i)) % mod
	}
	equal(t, within(t, 200, func() int { return sumCounts(unique) }), want)
	equal(t, within(t, 200, func() int { return sumCounts(newRandom().ints(n, 5, 5)) }), n*(n+1)/2%mod)
}
