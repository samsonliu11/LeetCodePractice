package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, subsequencePairCount([]int{1, 2, 3, 4}), 10)
	equal(t, subsequencePairCount([]int{10, 20, 30}), 2)
	equal(t, subsequencePairCount([]int{1, 1, 1, 1}), 50)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 300; round++ {
		nums, want := r.ints(r.between(1, 7), 1, r.pick(6, 200)), 0
		gcd := func(a, b int) int {
			for b > 0 {
				a, b = b, a%b
			}
			return a
		}
		var assign func(i, a, b int)
		assign = func(i, a, b int) {
			if i == len(nums) {
				if a == b && a > 0 {
					want++
				}
				return
			}
			assign(i+1, a, b)
			assign(i+1, gcd(a, nums[i]), b)
			assign(i+1, a, gcd(b, nums[i]))
		}
		assign(0, 0, 0)
		equal(t, subsequencePairCount(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	const mod = 1_000_000_007
	three, two := 1, 1
	for range 200 {
		three, two = three*3%mod, two*2%mod
	}
	r := newRandom()
	equal(t, within(t, 300, func() int { return subsequencePairCount(r.ints(200, 200, 200)) }), (three-2*two+1+2*mod)%mod)
	within(t, 300, func() int { return subsequencePairCount(r.ints(200, 1, 200)) })
}
