package solution

import (
	"math/big"
	"math/bits"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, magicalSum(5, 5, []int{1, 10, 100, 10000, 1000000}), 991600007)
	equal(t, magicalSum(2, 2, []int{5, 4, 3, 2, 1}), 170)
	equal(t, magicalSum(1, 1, []int{28}), 28)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 400 {
		m, nums := r.between(1, 5), r.ints(r.between(1, 5), 1, r.pick(3, 100000000))
		want := make([]int, m+1)
		var build func(left, sum, product int)
		build = func(left, sum, product int) {
			if left == 0 {
				want[bits.OnesCount(uint(sum))] += product
				return
			}
			for i, x := range nums {
				build(left-1, sum+1<<i, product*x%1000000007)
			}
		}
		build(m, 0, 1)
		for k := 1; k <= m; k++ {
			equal(t, magicalSum(m, k, nums), want[k]%1000000007, m, k, nums)
		}
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 50)
	for i := range nums {
		nums[i] = 100000000 - i
	}
	// Over all k every sequence counts once: (sum of nums)^30.
	sum, all := 0, 0
	for _, x := range nums {
		sum += x
	}
	for k := 1; k <= 30; k += 1 {
		all += magicalSum(30, k, nums)
	}
	want := new(big.Int).Exp(big.NewInt(int64(sum)), big.NewInt(30), big.NewInt(1000000007))
	equal(t, all%1000000007, int(want.Int64()))
	within(t, 150, func() int { return magicalSum(30, 30, nums) })
	// Thirty different indices out of fifty.
	for i := range nums {
		nums[i] = 1
	}
	distinct := new(big.Int).MulRange(21, 50)
	equal(t, magicalSum(30, 30, nums), int(distinct.Mod(distinct, big.NewInt(1000000007)).Int64()))
}
