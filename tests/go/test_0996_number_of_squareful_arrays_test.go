package solution

import (
	"fmt"
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, numSquarefulPerms([]int{1, 17, 8}), 2)
	equal(t, numSquarefulPerms([]int{2, 2, 2}), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	found := 0
	for round := 0; round < 1500; round++ {
		nums := make([]int, r.between(1, 7))
		for i := range nums {
			nums[i] = r.pick(1, 3, 6, 8, 10, 15, 17, 2, 7, 0)
		}
		seen := map[string]bool{}
		permute(slices.Clone(nums), func(p []int) {
			for i := 1; i < len(p); i++ {
				root := 0
				for root*root < p[i]+p[i-1] {
					root++
				}
				if root*root != p[i]+p[i-1] {
					return
				}
			}
			seen[fmt.Sprint(p)] = true
		})
		found += len(seen)
		equal(t, numSquarefulPerms(nums), len(seen), nums)
	}
	ok(t, found > 200, found)
}

func TestLarge(t *testing.T) {
	equal(t, within(t, 100, func() int { return numSquarefulPerms(newRandom().ints(12, 2, 2)) }), 1)
	equal(t, numSquarefulPerms([]int{1000000000, 1000000000}), 0)
	equal(t, numSquarefulPerms([]int{999950884, 0}), 2)
}
