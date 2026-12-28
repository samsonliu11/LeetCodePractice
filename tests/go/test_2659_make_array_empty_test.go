package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countOperationsToEmptyArray([]int{3, 4, -1}), int64(5))
	equal(t, countOperationsToEmptyArray([]int{1, 2, 4, 3}), int64(5))
	equal(t, countOperationsToEmptyArray([]int{1, 2, 3}), int64(3))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		n := r.between(1, 10)
		nums := r.Perm(n)
		for i := range nums {
			nums[i] = nums[i]*200000000 - 1000000000
		}
		queue, want := slices.Clone(nums), int64(0)
		for ; len(queue) > 0; want++ {
			first := queue[0]
			if first == slices.Min(queue) {
				queue = queue[1:]
			} else {
				queue = append(queue[1:], first)
			}
		}
		equal(t, countOperationsToEmptyArray(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	falling := make([]int, n)
	for i := range falling {
		falling[i] = -i
	}
	equal(t, within(t, 150, func() int64 { return countOperationsToEmptyArray(falling) }), int64(n*(n+1)/2))
}
