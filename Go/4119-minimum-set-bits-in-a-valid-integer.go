// Time: O((n + 2^b) * b), b = 17 bits
// Space: O(2^b)
// Topic: Array, Bit Manipulation, Sliding Window, Dynamic Programming

import "math/bits"

func minSetBits(nums []int, k int) int {
	const width = 17
	const full = 1<<width - 1
	// covers[set] tells whether set contains one of the window values completely.
	covers := make([]bool, full+1)
	var lastZero [width]int
	for b := range lastZero {
		lastZero[b] = -1
	}
	for i, x := range nums {
		value := 0
		for b := range lastZero {
			if x>>b&1 == 0 {
				lastZero[b] = i
			}
			if lastZero[b] <= i-k {
				value |= 1 << b
			}
		}
		if i >= k-1 {
			covers[value] = true
		}
	}
	for b := range width {
		for set := range covers {
			if set>>b&1 == 1 && covers[set^1<<b] {
				covers[set] = true
			}
		}
	}
	// y misses a window exactly when its complement contains the window value.
	best := -1
	for y := range covers {
		if !covers[full^y] {
			if count := bits.OnesCount(uint(y)); best < 0 || count < best {
				best = count
			}
		}
	}
	return best
}
