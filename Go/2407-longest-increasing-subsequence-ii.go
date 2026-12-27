// Time: O(n log V), where V is the largest value
// Space: O(V)
// Topic: Segment Tree, Dynamic Programming

import "slices"

func lengthOfLIS(nums []int, k int) int {
	size := slices.Max(nums) + 1
	// Leaf size+x holds the longest valid subsequence ending in x.
	tree := make([]int, 2*size)
	longest := 0
	for _, x := range nums {
		best := 0
		for low, high := max(1, x-k)+size, x+size; low < high; low, high = low/2, high/2 {
			if low%2 == 1 {
				best = max(best, tree[low])
				low++
			}
			if high%2 == 1 {
				high--
				best = max(best, tree[high])
			}
		}
		best++
		longest = max(longest, best)
		for at := x + size; at > 0 && tree[at] < best; at /= 2 {
			tree[at] = best
		}
	}
	return longest
}
