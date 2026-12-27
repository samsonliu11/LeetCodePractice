package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, smallestRange([][]int{{4, 10, 15, 24, 26}, {0, 9, 12, 20}, {5, 18, 22, 30}}), []int{20, 24})
	equal(t, smallestRange([][]int{{1, 2, 3}, {1, 2, 3}, {1, 2, 3}}), []int{1, 1})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for round := 0; round < 1500; round++ {
		nums := make([][]int, r.between(1, 4))
		for i := range nums {
			nums[i] = sorted(r.ints(r.between(1, 5), -8, 8))
		}
		var want []int
		for low := -8; low <= 8; low++ {
			for high := low; high <= 8; high++ {
				covers := true
				for _, list := range nums {
					covers = covers && slices.ContainsFunc(list, func(x int) bool { return low <= x && x <= high })
				}
				if covers && (want == nil || high-low < want[1]-want[0]) {
					want = []int{low, high}
				}
			}
		}
		equal(t, smallestRange(nums), want, nums)
	}
}

func TestLarge(t *testing.T) {
	r := newRandom()
	nums := make([][]int, 3500)
	for i := range nums {
		nums[i] = sorted(r.ints(50, -100000, 100000))
	}
	within(t, 500, func() []int { return smallestRange(nums) })
}
