// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Greedy

import "math"

func minSwap(nums1 []int, nums2 []int) int {
	// Costs of the prefix when its last position is kept or swapped.
	kept, swapped := 0, 1
	for i := 1; i < len(nums1); i++ {
		nextKept, nextSwapped := math.MaxInt-1, math.MaxInt-1
		if nums1[i-1] < nums1[i] && nums2[i-1] < nums2[i] {
			nextKept, nextSwapped = kept, swapped+1
		}
		if nums1[i-1] < nums2[i] && nums2[i-1] < nums1[i] {
			nextKept = min(nextKept, swapped)
			nextSwapped = min(nextSwapped, kept+1)
		}
		kept, swapped = nextKept, nextSwapped
	}
	return min(kept, swapped)
}
