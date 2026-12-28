// Time: O(n log v), v = value range
// Space: O(n + v)
// Topic: Bit Manipulation, Trie, Sliding Window, Monotonic Queue

import "math/bits"

func maxXor(nums []int, k int) int {
	const leaves = 1 << 15
	// Heap-shaped binary trie: counts[leaves+p] is how often prefix p is in the window.
	counts := make([]int32, 2*leaves)
	change := func(prefix int, by int32) {
		for i := leaves + prefix; i > 0; i /= 2 {
			counts[i] += by
		}
	}
	n := len(nums)
	prefix := make([]int, n+1)
	for i, x := range nums {
		prefix[i+1] = prefix[i] ^ x
	}
	lows, highs := make([]int, 0, n), make([]int, 0, n)
	best, left, lowHead, highHead := 0, 0, 0, 0
	for right, x := range nums {
		change(prefix[right], 1)
		for len(lows) > lowHead && nums[lows[len(lows)-1]] >= x {
			lows = lows[:len(lows)-1]
		}
		lows = append(lows, right)
		for len(highs) > highHead && nums[highs[len(highs)-1]] <= x {
			highs = highs[:len(highs)-1]
		}
		highs = append(highs, right)
		for nums[highs[highHead]]-nums[lows[lowHead]] > k {
			change(prefix[left], -1)
			left++
			if lows[lowHead] < left {
				lowHead++
			}
			if highs[highHead] < left {
				highHead++
			}
		}
		i := 1
		for wanted := prefix[right+1] ^ (leaves - 1) | leaves; i < leaves; {
			// Follow the opposite bit whenever some prefix in the window has it.
			depth := bits.Len(uint(i))
			i = 2*i | wanted>>(15-depth)&1
			if counts[i] == 0 {
				i ^= 1
			}
		}
		best = max(best, prefix[right+1]^(i-leaves))
	}
	return best
}
