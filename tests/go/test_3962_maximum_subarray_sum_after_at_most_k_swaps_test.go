package solution

import (
	"fmt"
	"maps"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxSum([]int{1, -1, 0, 2}, 1), int64(3))
	equal(t, maxSum([]int{4, 3, 2, 4}, 2), int64(13))
	equal(t, maxSum([]int{-1, -2}, 0), int64(-1))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 400; round++ {
		n := r.between(1, 6)
		nums := r.ints(n, -r.pick(3, 50), 5)
		level := map[string][]int{fmt.Sprint(nums): nums}
		best := -1 << 60
		for k := 0; k <= n; k++ {
			next := maps.Clone(level)
			for _, a := range level {
				for i := range a {
					sum := 0
					for _, x := range a[i:] {
						sum += x
						best = max(best, sum)
					}
					for j := range i {
						b := slices.Clone(a)
						b[i], b[j] = b[j], b[i]
						next[fmt.Sprint(b)] = b
					}
				}
			}
			equal(t, maxSum(nums, k), int64(best), nums, k)
			level = next
		}
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := r.ints(1500, -100000, 100000)
	for _, k := range []int{0, 1, 300, 750, 1500} {
		within(t, 1000, func() int64 { return maxSum(nums, k) })
	}
	equal(t, maxSum(r.ints(1500, 100000, 100000), 700), int64(150000000))
}
