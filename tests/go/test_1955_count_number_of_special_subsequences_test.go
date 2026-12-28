package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countSpecialSubsequences([]int{0, 1, 2, 2}), 3)
	equal(t, countSpecialSubsequences([]int{2, 2, 0, 0}), 0)
	equal(t, countSpecialSubsequences([]int{0, 1, 2, 0, 1, 2}), 7)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		nums := r.ints(r.between(1, 11), 0, 2)
		want := 0
		for mask := range 1 << len(nums) {
			at, valid := -1, true
			for i, x := range nums {
				if mask>>i&1 == 1 {
					valid = valid && (x == at || x == at+1)
					at = x
				}
			}
			if valid && at == 2 {
				want++
			}
		}
		equal(t, countSpecialSubsequences(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const mod = 1000000007
	nums, power := make([]int, 99999), 1
	for i := range nums {
		nums[i] = i / 33333
	}
	for range 33333 {
		power = power * 2 % mod
	}
	power--
	want := power * power % mod * power % mod
	equal(t, within(t, 20, func() int { return countSpecialSubsequences(nums) }), want)
}
