package solution

import (
	"strconv"
	"strings"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, countExcellentPairs([]int{1, 2, 3, 1}, 3), int64(5))
	equal(t, countExcellentPairs([]int{5, 1, 1}, 10), int64(0))
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 3000 {
		nums, k := r.ints(r.between(1, 12), 1, r.pick(6, 100, 1000000000)), r.between(1, r.pick(5, 60))
		want, seen := int64(0), map[[2]int]bool{}
		for _, a := range nums {
			for _, b := range nums {
				if pair := [2]int{a, b}; !seen[pair] {
					seen[pair] = true
					if strings.Count(strconv.FormatInt(int64(a|b), 2)+strconv.FormatInt(int64(a&b), 2), "1") >= k {
						want++
					}
				}
			}
		}
		equal(t, countExcellentPairs(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	nums := make([]int, 100000)
	for i := range nums {
		nums[i] = i + 1
	}
	equal(t, within(t, 60, func() int64 { return countExcellentPairs(nums, 1) }), int64(10000000000))
	equal(t, countExcellentPairs(nums, 60), int64(0))
	equal(t, countExcellentPairs([]int{1<<29 - 1}, 58), int64(1))
}
