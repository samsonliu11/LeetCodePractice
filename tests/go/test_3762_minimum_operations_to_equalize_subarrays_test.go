package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, minOperations([]int{1, 4, 7}, 3, [][]int{{0, 1}, {0, 2}}), []int64{1, 2})
	equal(t, minOperations([]int{1, 2, 4}, 2, [][]int{{0, 2}, {0, 0}, {1, 2}}), []int64{-1, 0, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1000 {
		n, k := r.between(1, 10), r.between(1, 4)
		nums := r.ints(n, 1, r.pick(6, 60))
		if r.Intn(3) > 0 {
			for i := range nums {
				nums[i] = nums[i]*k + 1
			}
		}
		var queries [][]int
		var want []int64
		for left := range n {
			for right := left; right < n; right++ {
				queries = append(queries, []int{left, right})
				best := int64(-1)
				for _, target := range nums[left : right+1] {
					cost := 0
					for _, x := range nums[left : right+1] {
						gap := max(x-target, target-x)
						if gap%k > 0 {
							cost = -1
							break
						}
						cost += gap / k
					}
					if cost >= 0 && (best < 0 || int64(cost) < best) {
						best = int64(cost)
					}
				}
				want = append(want, best)
			}
		}
		equal(t, minOperations(nums, k, queries), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	n := 40000
	nums, queries := make([]int, n), make([][]int, n)
	for i := range nums {
		nums[i] = 25000*i + 1
		a, b := r.Intn(n), r.Intn(n)
		queries[i] = []int{min(a, b), max(a, b)}
	}
	got := within(t, 100, func() []int64 { return minOperations(nums, 25000, queries) })
	for i, query := range queries {
		// Consecutive integers: distances to the middle.
		size := query[1] - query[0] + 1
		equal(t, got[i], int64(size/2)*int64((size+1)/2), query)
	}
	random := r.ints(n, 1, 1000000000)
	within(t, 100, func() []int64 { return minOperations(random, 1, queries) })
	equal(t, minOperations([]int{1, 1000000000}, 1000000000, [][]int{{0, 1}, {1, 1}}), []int64{-1, 0})
}
