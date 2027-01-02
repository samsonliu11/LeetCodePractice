package solution

import (
	"math/big"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, getFinalState([]int{2, 1, 3, 5, 6}, 5, 2), []int{8, 4, 6, 5, 6})
	equal(t, getFinalState([]int{100000, 2000}, 2, 1000000), []int{999999307, 999999993})
	equal(t, getFinalState([]int{1000000000, 3}, 1000000000, 1), []int{1000000000, 3})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	mod := big.NewInt(1000000007)
	for range 3000 {
		n := r.between(1, 7)
		nums := r.ints(n, 1, r.pick(3, 20, 1000000000))
		k, multiplier := r.between(1, r.pick(5, 60)), r.pick(1, 2, 3, 10, 1000000)
		original := slices.Clone(nums)
		exact := make([]*big.Int, n)
		for i, x := range nums {
			exact[i] = big.NewInt(int64(x))
		}
		for range k {
			least := 0
			for i := range exact {
				if exact[i].Cmp(exact[least]) < 0 {
					least = i
				}
			}
			exact[least].Mul(exact[least], big.NewInt(int64(multiplier)))
		}
		want := make([]int, n)
		for i, x := range exact {
			want[i] = int(new(big.Int).Mod(x, mod).Int64())
		}
		equal(t, getFinalState(nums, k, multiplier), want, nums, k, multiplier)
		equal(t, nums, original)
	}
}

func TestLarge(t *testing.T) {
	const n, mod = 10000, 1000000007
	// One large value forces about thirty doublings of every other value.
	nums := make([]int, n)
	for i := range nums {
		nums[i] = 1
	}
	nums[n-1] = 1000000000
	got := within(t, 300, func() []int { return getFinalState(nums, 29*(n-1), 2) })
	for i, x := range got[:n-1] {
		equal(t, x, 1<<29, i)
	}
	equal(t, got[n-1], 1000000000)
	// A whole number of rounds multiplies equal values alike.
	power := 1
	for range 100000 {
		power = power * 1000000 % mod
	}
	nums[n-1] = 1
	got = within(t, 300, func() []int { return getFinalState(nums, 1000000000, 1000000) })
	for i, x := range got {
		equal(t, x, power, i)
	}
	r := newRandom()
	within(t, 300, func() []int { return getFinalState(r.ints(n, 1, 1000000000), 1000000000, 2) })
}
