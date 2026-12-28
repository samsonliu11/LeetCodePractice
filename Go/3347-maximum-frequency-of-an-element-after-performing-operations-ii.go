// Time: O(n log n)
// Space: O(n)
// Topic: Array, Sorting, Two Pointers, Sliding Window

import "slices"

func maxFrequency(nums []int, k int, numOperations int) int {
	ordered := slices.Clone(nums)
	slices.Sort(ordered)
	n, best := len(ordered), 0
	// A target that is no element: all numbers of a range of width 2k have to be changed.
	left := 0
	for right, x := range ordered {
		for x-ordered[left] > 2*k {
			left++
		}
		best = max(best, min(right-left+1, numOperations))
	}
	// A target that is an element: its copies are free.
	from, to := 0, 0
	for i := 0; i < n; {
		next, x := i, ordered[i]
		for next < n && ordered[next] == x {
			next++
		}
		for x-ordered[from] > k {
			from++
		}
		for to < n && ordered[to]-x <= k {
			to++
		}
		best = max(best, min(to-from, next-i+numOperations))
		i = next
	}
	return best
}
