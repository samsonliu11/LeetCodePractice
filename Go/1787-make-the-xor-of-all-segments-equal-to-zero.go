// Time: O(n * V), where V = 1024 bounds the values
// Space: O(V)
// Topic: Dynamic Programming, Bit Manipulation, Counting

import "math"

func minChanges(nums []int, k int) int {
	const values = 1 << 10
	// All windows vanish iff positions with equal index modulo k share a value and the k shared
	// values have XOR 0. kept[x] is the most elements kept with XOR x, using present values only.
	var kept [values]int
	for x := 1; x < values; x++ {
		kept[x] = math.MinInt / 2
	}
	common, weakest := 0, math.MaxInt
	for start := range k {
		var counts [values]int
		var present []int
		most := 0
		for i := start; i < len(nums); i += k {
			if counts[nums[i]] == 0 {
				present = append(present, nums[i])
			}
			counts[nums[i]]++
			most = max(most, counts[nums[i]])
		}
		common += most
		weakest = min(weakest, most)
		var next [values]int
		for x := range next {
			next[x] = math.MinInt / 2
		}
		for _, value := range present {
			for x, count := range kept {
				next[x^value] = max(next[x^value], count+counts[value])
			}
		}
		kept = next
	}
	// Rewriting one whole class frees all others to keep their most common value.
	return len(nums) - max(kept[0], common-weakest)
}
