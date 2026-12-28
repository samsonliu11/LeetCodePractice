// Time: O(n + q)
// Space: O(n + v), v = max(nums)
// Topic: Array, Bit Manipulation, Prefix Sum, Two Pointers

import (
	"math/rand"
	"slices"
)

func validSubarrays(nums []int, k int, queries [][]int) []bool {
	n := len(nums)
	limit := slices.Max(nums) + 1
	// All counts are even iff random 64-bit keys cancel out, up to an error chance of 2^-64.
	keys := make([]uint64, limit)
	parity := make([]uint64, n+1)
	for i, x := range nums {
		if keys[x] == 0 {
			keys[x] = rand.Uint64() | 1
		}
		parity[i+1] = parity[i] ^ keys[x]
	}
	// starts returns for every r the smallest l such that [l, r] has at most size distinct numbers.
	starts := func(size int) []int32 {
		start, count := make([]int32, n), make([]int32, limit)
		left, distinct := 0, 0
		for right, x := range nums {
			if count[x]++; count[x] == 1 {
				distinct++
			}
			for ; distinct > size; left++ {
				if count[nums[left]]--; count[nums[left]] == 0 {
					distinct--
				}
			}
			start[right] = int32(left)
		}
		return start
	}
	from, until := starts(k), starts(k-1)
	answer := make([]bool, len(queries))
	for i, q := range queries {
		left, right := int32(q[0]), q[1]
		answer[i] = from[right] <= left && left < until[right] && parity[q[0]] == parity[right+1]
	}
	return answer
}
