package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, validSubarrays([]int{1, 2, 2, 1}, 2, [][]int{{0, 1}, {0, 3}, {1, 2}}), []bool{false, true, false})
	equal(t, validSubarrays([]int{3, 3, 3}, 1, [][]int{{1, 2}, {0, 2}}), []bool{true, false})
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 1500 {
		n := r.between(2, 14)
		nums := r.ints(n, 1, r.between(1, 4))
		k := r.between(1, min(n, 4))
		var queries [][]int
		var want []bool
		for left := range n {
			counts := map[int]int{}
			for right := left; right < n; right++ {
				counts[nums[right]]++
				if right == left {
					continue
				}
				valid := len(counts) == k
				for _, count := range counts {
					valid = valid && count%2 == 0
				}
				queries = append(queries, []int{left, right})
				want = append(want, valid)
			}
		}
		equal(t, validSubarrays(nums, k, queries), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums, queries := make([]int, n), make([][]int, n)
	for i := range n {
		nums[i], queries[i] = i%(n/2)+1, []int{i / 2, n - 1 - i/2}
	}
	queries[1] = []int{0, n - 1}
	got := within(t, 100, func() []bool { return validSubarrays(nums, n/2, queries) })
	equal(t, got[1], true)
	equal(t, got[2], false)
	equal(t, validSubarrays(nums, n/2-1, queries[1:2]), []bool{false})
}
