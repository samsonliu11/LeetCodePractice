// Time: O(n log V), where V is the largest value
// Space: O(n + V)
// Topic: Dynamic Programming, Fenwick Tree

import "slices"

func maxAlternatingSum(nums []int, k int) int64 {
	top := slices.Max(nums)
	// Fenwick trees of prefix maxima. below is indexed by value and above by the mirrored value,
	// so each query covers exactly the strictly smaller or strictly larger values.
	below, above := make([]int, top+1), make([]int, top+1)
	raise := func(tree []int, at, sum int) {
		for ; at <= top; at += at & -at {
			tree[at] = max(tree[at], sum)
		}
	}
	query := func(tree []int, at int) int {
		sum := 0
		for ; at > 0; at &= at - 1 {
			sum = max(sum, tree[at])
		}
		return sum
	}
	// rise[i] and fall[i] are the best sums ending at i, alone or with a last step up or down.
	rise, fall := make([]int, len(nums)), make([]int, len(nums))
	best := 0
	for i, x := range nums {
		if j := i - k; j >= 0 {
			raise(below, nums[j], fall[j])
			raise(above, top+1-nums[j], rise[j])
		}
		rise[i] = x + query(below, x-1)
		fall[i] = x + query(above, top-x)
		best = max(best, rise[i], fall[i])
	}
	return int64(best)
}
