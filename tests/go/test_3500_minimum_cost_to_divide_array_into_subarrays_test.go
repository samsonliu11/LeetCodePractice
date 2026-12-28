package solution

import (
	"math"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, minimumCost([]int{3, 1, 4}, []int{4, 6, 6}, 1), int64(110))
	equal(t, minimumCost([]int{4, 8, 5, 1, 14, 2, 2, 12, 1}, []int{7, 2, 8, 4, 2, 2, 1, 1, 2}, 7), int64(985))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n, limit := r.between(1, 10), r.pick(5, 1000)
		nums, cost, k := r.ints(n, 1, limit), r.ints(n, 1, limit), r.between(1, limit)
		want := math.MaxInt
		for mask := range 1 << (n - 1) {
			total, sum, costs, part := 0, 0, 0, 1
			for i := range n {
				sum += nums[i]
				costs += cost[i]
				if i == n-1 || mask>>i&1 == 1 {
					total += (sum + k*part) * costs
					costs = 0
					part++
				}
			}
			want = min(want, total)
		}
		equal(t, minimumCost(nums, cost, k), int64(want), nums, cost, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n := 1000
	nums, cost := r.ints(n, 1, 1000), r.ints(n, 1, 1000)
	// Quadratic recurrence over all previous split points.
	sums, costs, best := make([]int, n+1), make([]int, n+1), make([]int, n+1)
	for i := range n {
		sums[i+1], costs[i+1] = sums[i]+nums[i], costs[i]+cost[i]
	}
	for _, k := range []int{1, 30, 1000} {
		for i := 1; i <= n; i++ {
			best[i] = math.MaxInt
			for j := range i {
				best[i] = min(best[i], best[j]+sums[i]*(costs[i]-costs[j])+k*(costs[n]-costs[j]))
			}
		}
		equal(t, within(t, 20, func() int64 { return minimumCost(nums, cost, k) }), int64(best[n]))
	}
	for i := range n {
		nums[i], cost[i] = 1000, 1000
	}
	equal(t, minimumCost(nums[:1], cost[:1], 1000), int64(2000000))
	ok(t, minimumCost(nums, cost, 1000) < 1000000*1001000, "one part costs more")
}
