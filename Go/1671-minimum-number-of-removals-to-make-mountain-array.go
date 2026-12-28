// Time: O(n log n)
// Space: O(n)
// Topic: Array, Binary Search, Dynamic Programming

import "slices"

func minimumMountainRemovals(nums []int) int {
	n := len(nums)
	// climb[i] is the length of the longest strictly rising subsequence that ends at i.
	climb := func(at func(int) int) []int {
		length, tails := make([]int, n), []int{}
		for i := range n {
			x := at(i)
			k, _ := slices.BinarySearch(tails, x)
			if k == len(tails) {
				tails = append(tails, x)
			}
			tails[k] = x
			length[i] = k + 1
		}
		return length
	}
	left := climb(func(i int) int { return nums[i] })
	right := climb(func(i int) int { return nums[n-1-i] })
	longest := 0
	for i := range nums {
		if up, down := left[i], right[n-1-i]; up > 1 && down > 1 {
			longest = max(longest, up+down-1)
		}
	}
	return n - longest
}
