package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCost([]int{1, 3, 5, 2}, []int{2, 3, 1, 14}), int64(8))
	equal(t, minCost([]int{2, 2, 2, 2, 2}, []int{4, 2, 8, 1, 3}), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 9)
		nums, cost := r.ints(n, 1, 30), r.ints(n, 1, r.pick(3, 1000000))
		want := math.MaxInt
		for target := 1; target <= 30; target++ {
			sum := 0
			for i, x := range nums {
				sum += max(x-target, target-x) * cost[i]
			}
			want = min(want, sum)
		}
		equal(t, minCost(nums, cost), int64(want), nums, cost)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, cost := make([]int, n), make([]int, n)
	for i := range n {
		nums[i], cost[i] = 1+i%2*999999, 1+i%2*89999
	}
	equal(t, within(t, 100, func() int64 { return minCost(nums, cost) }), int64(50000*999999))
	equal(t, minCost([]int{5}, []int{1000000}), int64(0))
}
