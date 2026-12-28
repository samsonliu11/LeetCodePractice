package solution

import (
	"math/big"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countOfPairs([]int{2, 3, 2}), 4)
	equal(t, countOfPairs([]int{5, 5, 5, 5}), 126)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		nums := r.ints(r.between(1, 5), 1, r.between(1, 7))
		var count func(i, a, b int) int
		count = func(i, a, b int) int {
			if i == len(nums) {
				return 1
			}
			total := 0
			for x := a; x <= nums[i]; x++ {
				if nums[i]-x <= b {
					total += count(i+1, x, nums[i]-x)
				}
			}
			return total
		}
		equal(t, countOfPairs(nums), count(0, 0, 100), nums)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 2000)
	for i := range nums {
		nums[i] = 1000
	}
	want := new(big.Int).Binomial(3000, 1000)
	equal(t, within(t, 5, func() int { return countOfPairs(nums) }), int(want.Mod(want, big.NewInt(1000000007)).Int64()))
	for i := range nums {
		nums[i] = 1 + 999*(i%2)
	}
	equal(t, countOfPairs(nums), 0)
	equal(t, countOfPairs([]int{1000}), 1001)
}
