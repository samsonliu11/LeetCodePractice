package solution

import "testing"

func TestExamples(t *testing.T) {
	equal(t, countSubarrays([]int{3, 2, 1, 4, 5}, 4), 3)
	equal(t, countSubarrays([]int{2, 3, 1}, 3), 1)
}

func TestRandom(t *testing.T) {
	r := newRandom()
	for range 2000 {
		n := r.between(1, 10)
		nums, k, want := r.Perm(n), r.between(1, n), 0
		for i := range nums {
			nums[i]++
		}
		for i := range nums {
			for j := i; j < n; j++ {
				if sorted(nums[i : j+1])[(j-i)/2] == k {
					want++
				}
			}
		}
		equal(t, countSubarrays(nums, k), want, nums, k)
	}
}

func TestLarge(t *testing.T) {
	n := 100000
	nums := rising(1, n)
	// Around the middle of a sorted array the left part is as long or one shorter.
	equal(t, within(t, 10, func() int { return countSubarrays(nums, n/2) }), n)
	equal(t, countSubarrays(nums, 1), 2)
	equal(t, countSubarrays(nums, n), 1)
}

// rising returns n consecutive integers.
func rising(from, n int) []int {
	row := make([]int, n)
	for i := range row {
		row[i] = from + i
	}
	return row
}
