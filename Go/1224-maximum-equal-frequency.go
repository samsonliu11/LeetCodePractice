// Time: O(n)
// Space: O(n + v), v = max(nums)
// Topic: Array, Hash Table, Counting

import "slices"

func maxEqualFreq(nums []int) int {
	count := make([]int, slices.Max(nums)+1)
	// having[f] is how many numbers occur exactly f times.
	having := make([]int, len(nums)+2)
	most, best := 0, 0
	for i, x := range nums {
		size := i + 1
		having[count[x]]--
		count[x]++
		having[count[x]]++
		most = max(most, count[x])
		switch {
		case most == 1,
			// Drop a number that occurs once; all others share the top frequency.
			having[most]*most == size-1,
			// Lower the only number with the top frequency to the level of the rest.
			having[most] == 1 && having[most-1]*(most-1) == size-most:
			best = size
		}
	}
	return best
}
