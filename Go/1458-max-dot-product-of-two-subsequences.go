// Time: O(mn)
// Space: O(n)
// Topic: Array, Dynamic Programming

import "math"

func maxDotProduct(nums1 []int, nums2 []int) int {
	// best[j] is the answer for the scanned part of nums1 and nums2[:j].
	best := make([]int, len(nums2)+1)
	for j := range best {
		best[j] = math.MinInt
	}
	for _, x := range nums1 {
		diagonal := best[0]
		for j, y := range nums2 {
			above := best[j+1]
			// The pair starts a new subsequence or extends a profitable one.
			best[j+1] = max(above, best[j], x*y+max(diagonal, 0))
			diagonal = above
		}
	}
	return best[len(nums2)]
}
