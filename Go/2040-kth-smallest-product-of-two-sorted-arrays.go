// Time: O((m + n) log v), v = range of products
// Space: O(m + n)
// Topic: Array, Binary Search, Two Pointers

import "sort"

func kthSmallestProduct(nums1 []int, nums2 []int, k int64) int64 {
	n := len(nums2)
	// A negative factor a equals the positive factor -a with nums2 negated and reversed.
	negated := make([]int, n)
	for i, x := range nums2 {
		negated[n-1-i] = -x
	}
	zeros := sort.SearchInts(nums1, 0)
	positive := sort.SearchInts(nums1, 1)
	opposite := make([]int, zeros)
	for i, x := range nums1[:zeros] {
		opposite[zeros-1-i] = -x
	}
	// count returns the products of factors > 0 with row that are at most limit; both increase.
	count := func(factors, row []int, limit int) int {
		total := 0
		if limit >= 0 {
			fits := n
			for _, a := range factors {
				for fits > 0 && a*row[fits-1] > limit {
					fits--
				}
				total += fits
			}
			return total
		}
		fits := 0
		for _, a := range factors {
			for fits < n && a*row[fits] <= limit {
				fits++
			}
			total += fits
		}
		return total
	}
	bound := max(-nums1[0], nums1[len(nums1)-1]) * max(-nums2[0], nums2[n-1])
	low, high := -bound, bound
	for low < high {
		// Shift right rounds down for negative numbers too.
		middle := (low + high) >> 1
		total := count(nums1[positive:], nums2, middle) + count(opposite, negated, middle)
		if middle >= 0 {
			total += (positive - zeros) * n
		}
		if total >= int(k) {
			high = middle
		} else {
			low = middle + 1
		}
	}
	return int64(low)
}
