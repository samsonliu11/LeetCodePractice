// Time: O(log(min(m, n)))
// Space: O(1)
// Topic: Array, Binary Search

import "math"

func findMedianSortedArrays(nums1 []int, nums2 []int) float64 {
	if len(nums1) > len(nums2) {
		nums1, nums2 = nums2, nums1
	}
	m, n := len(nums1), len(nums2)
	half := (m + n + 1) / 2
	// Find how many of the smallest half numbers come from nums1.
	low, high := 0, m
	for low < high {
		i := (low + high) / 2
		if nums1[i] < nums2[half-i-1] {
			low = i + 1
		} else {
			high = i
		}
	}
	i, j := low, half-low
	left, right := math.MinInt, math.MaxInt
	if i > 0 {
		left = nums1[i-1]
	}
	if j > 0 {
		left = max(left, nums2[j-1])
	}
	if (m+n)%2 == 1 {
		return float64(left)
	}
	if i < m {
		right = nums1[i]
	}
	if j < n {
		right = min(right, nums2[j])
	}
	return float64(left+right) / 2
}
