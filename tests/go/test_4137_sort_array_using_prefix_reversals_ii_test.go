package solution

import (
	"slices"
	"testing"
)

func TestExamples(t *testing.T) {
	equal(t, sortArray([]int{3, 2, 0, 1}, []int{2, 3, 4}, []int{2, 3, 7}), 9)
	equal(t, sortArray([]int{2, 1, 0}, []int{2, 1}, []int{5, 8}), -1)
	equal(t, sortArray([]int{0, 1, 3, 2}, []int{2, 3, 4}, []int{1, 1, 9}), 12)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 300 {
		n := r.between(1, 5)
		nums, pre := r.Perm(n), r.Perm(n)[:r.between(1, n)]
		for i := range pre {
			pre[i]++
		}
		cost := r.ints(len(pre), 1, 10)
		// Relax all reachable arrangements until nothing changes.
		reached := map[string]int{string(letters(nums)): 0}
		for changed := true; changed; {
			changed = false
			for at, spent := range reached {
				for i, size := range pre {
					next := []byte(at)
					slices.Reverse(next[:size])
					if known, found := reached[string(next)]; !found || spent+cost[i] < known {
						reached[string(next)], changed = spent+cost[i], true
					}
				}
			}
		}
		want, found := reached["abcde"[:n]]
		if !found {
			want = -1
		}
		equal(t, sortArray(nums, pre, cost), want, nums, pre, cost)
	}
}

func letters(nums []int) []byte {
	row := make([]byte, len(nums))
	for i, x := range nums {
		row[i] = byte('a' + x)
	}
	return row
}

func TestLarge(t *testing.T) {
	nums := []int{7, 6, 5, 4, 3, 2, 1, 0}
	pre, cost := []int{1, 2, 3, 4, 5, 6, 7, 8}, []int{1, 1, 1, 1, 1, 1, 1, 100000}
	within(t, 400, func() int { return sortArray(nums, pre, cost) })
	cost[7] = 1
	equal(t, sortArray(nums, pre, cost), 1)
	equal(t, within(t, 400, func() int { return sortArray(nums, pre[:7], cost[:7]) }), -1)
	equal(t, sortArray([]int{0}, []int{1}, []int{5}), 0)
}
