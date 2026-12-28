package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minCost([]int{1, 2, 1, 2, 1, 3, 3}, 2), 8)
	equal(t, minCost([]int{1, 2, 1, 2, 1}, 2), 6)
	equal(t, minCost([]int{1, 2, 1, 2, 1}, 5), 10)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(1, 10)
		nums, k := r.ints(n, 0, r.between(0, n-1)), r.pick(1, 2, 5, 1000000000)
		want := math.MaxInt
		for mask := range 1 << (n - 1) {
			cost, counts := 0, map[int]int{}
			for i, x := range nums {
				counts[x]++
				if i == n-1 || mask>>i&1 == 1 {
					cost += k
					for _, c := range counts {
						if c > 1 {
							cost += c
						}
					}
					clear(counts)
				}
			}
			want = min(want, cost)
		}
		equal(t, minCost(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 1000)
	equal(t, within(t, 50, func() int { return minCost(nums, 1000000000) }), 1000001000)
	equal(t, minCost(nums, 1), 1000)
	for i := range nums {
		nums[i] = i
	}
	equal(t, within(t, 50, func() int { return minCost(nums, 7) }), 7)
}
