// Time: O(n log v) construction, O(log v + log n) per query, v = largest value
// Space: O(n log v)
// Topic: Design, Bit Manipulation, Prefix Sum, Binary Search

import "slices"

const valueBits = 15

type MajorityChecker struct {
	// ones[i][b] counts the values with bit b among the first i.
	ones   [][valueBits]int32
	places [][]int
}

func Constructor(arr []int) MajorityChecker {
	ones := make([][valueBits]int32, len(arr)+1)
	places := make([][]int, 1<<valueBits)
	for i, x := range arr {
		ones[i+1] = ones[i]
		for b := range valueBits {
			ones[i+1][b] += int32(x >> b & 1)
		}
		places[x] = append(places[x], i)
	}
	return MajorityChecker{ones, places}
}

func (this *MajorityChecker) Query(left int, right int, threshold int) int {
	// A strict majority dictates every bit, so only one candidate has to be verified.
	before, after := &this.ones[left], &this.ones[right+1]
	candidate := 0
	for b := range valueBits {
		if int(after[b]-before[b]) >= threshold {
			candidate |= 1 << b
		}
	}
	places := this.places[candidate]
	first, _ := slices.BinarySearch(places, left)
	if last := first + threshold - 1; last < len(places) && places[last] <= right {
		return candidate
	}
	return -1
}
