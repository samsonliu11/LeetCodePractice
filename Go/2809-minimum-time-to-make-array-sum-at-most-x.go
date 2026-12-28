// Time: O(n^2)
// Space: O(n)
// Topic: Array, Dynamic Programming, Greedy, Binary Search

import "slices"

func minimumTime(nums1 []int, nums2 []int, x int) int {
	n := len(nums1)
	order := make([]int, n)
	start, growth := 0, 0
	for i := range order {
		order[i] = i
		start += nums1[i]
		growth += nums2[i]
	}
	// Among the chosen indices, faster growing ones are cleared later.
	slices.SortFunc(order, func(a, b int) int { return nums2[a] - nums2[b] })
	// gain[t] is what a second number t+1 saves in addition. A new index enters at the first
	// second where it saves more; everything behind it moves back and saves its growth again.
	gain := make([]int, 0, n)
	for _, i := range order {
		a, b := nums1[i], nums2[i]
		low, high := 0, len(gain)
		for low < high {
			middle := (low + high) / 2
			if a+b*(middle+1) >= gain[middle] {
				high = middle
			} else {
				low = middle + 1
			}
		}
		gain = gain[:len(gain)+1]
		for j := len(gain) - 1; j > low; j-- {
			gain[j] = gain[j-1] + b
		}
		gain[low] = a + b*(low+1)
	}
	// Clearing an index twice wastes the first time, so n seconds are always enough.
	for t := 0; ; t++ {
		if start+growth*t <= x {
			return t
		}
		if t == n {
			return -1
		}
		start -= gain[t]
	}
}
