package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, maxTotalValue([]int{1, 3, 2}, 2), int64(4))
	equal(t, maxTotalValue([]int{4, 2, 5, 1}, 3), int64(12))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 800; round++ {
		nums := r.ints(r.between(1, 9), 0, r.pick(3, 1000000000))
		var values []int
		for i := range nums {
			for j := i; j < len(nums); j++ {
				values = append(values, slices.Max(nums[i:j+1])-slices.Min(nums[i:j+1]))
			}
		}
		slices.Sort(values)
		want := 0
		for k := 1; k <= len(values); k++ {
			want += values[len(values)-k]
			equal(t, maxTotalValue(nums, k), int64(want), nums, k)
		}
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 50000)
	for i := range nums {
		nums[i] = i % 2 * 1000000000
	}
	equal(t, within(t, 500, func() int64 { return maxTotalValue(nums, 100000) }), int64(100000*1000000000))
	mixed := newRandom().ints(50000, 0, 1000000000)
	within(t, 500, func() int64 { return maxTotalValue(mixed, 100000) })
}
