// Time: O(n log n + n log v), v = max(nums) - min(nums)
// Space: O(n)
// Topic: Array, Binary Search, Two Pointers, Sorting

import "slices"

func smallestDistancePair(nums []int, k int) int {
	ordered := slices.Clone(nums)
	slices.Sort(ordered)
	low, high := 0, ordered[len(ordered)-1]-ordered[0]
	for low < high {
		middle := (low + high) / 2
		pairs, left := 0, 0
		for right, x := range ordered {
			for x-ordered[left] > middle {
				left++
			}
			pairs += right - left
		}
		if pairs >= k {
			high = middle
		} else {
			low = middle + 1
		}
	}
	return low
}
