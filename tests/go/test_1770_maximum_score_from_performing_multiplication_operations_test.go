package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maximumScore([]int{1, 2, 3}, []int{3, 2, 1}), 14)
	equal(t, maximumScore([]int{-5, -3, -3, -2, 7, 1}, []int{-10, -5, 3, 4, 6}), 102)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		m := r.between(1, 8)
		nums, factors := r.ints(r.between(m, m+3), -1000, 1000), r.ints(m, -1000, 1000)
		want := math.MinInt
		for mask := range 1 << m {
			left, right, score := 0, len(nums)-1, 0
			for i, factor := range factors {
				if mask>>i&1 == 1 {
					score += factor * nums[left]
					left++
				} else {
					score += factor * nums[right]
					right--
				}
			}
			want = max(want, score)
		}
		equal(t, maximumScore(nums, factors), want, nums, factors)
	}
}

func TestLarge(t *testing.T) {
	nums, factors := make([]int, 100000), make([]int, 300)
	for i := range factors {
		factors[i] = -1000
	}
	for i := range 150 {
		nums[i], nums[99999-i] = -1000, -1000
	}
	equal(t, within(t, 20, func() int { return maximumScore(nums, factors) }), 300000000)
}
