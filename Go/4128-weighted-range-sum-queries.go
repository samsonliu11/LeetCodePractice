// Time: O(n + q log n)
// Space: O(n)
// Topic: Binary Indexed Tree, Prefix Sum

import "slices"

func rangeWeightedSum(nums []int, queries [][]int) []int64 {
	n := len(nums)
	nums = slices.Clone(nums)
	// Each entry holds the sums of x and of (index+1)*x over its range.
	tree := make([][2]int, n+1)
	for i, x := range nums {
		tree[i+1][0] += x
		tree[i+1][1] += (i + 1) * x
		if next := i + 1 + (i+1)&-(i+1); next <= n {
			tree[next][0] += tree[i+1][0]
			tree[next][1] += tree[i+1][1]
		}
	}
	prefix := func(i int) (int, int) {
		plain, weighted := 0, 0
		for ; i > 0; i &= i - 1 {
			plain += tree[i][0]
			weighted += tree[i][1]
		}
		return plain, weighted
	}
	answer := []int64{}
	for _, q := range queries {
		if q[0] == 1 {
			change := q[2] - nums[q[1]]
			nums[q[1]] = q[2]
			for i := q[1] + 1; i <= n; i += i & -i {
				tree[i][0] += change
				tree[i][1] += (q[1] + 1) * change
			}
			continue
		}
		plainLow, weightedLow := prefix(q[1])
		plainHigh, weightedHigh := prefix(q[2] + 1)
		// Weights restart at one, so every element loses q[1] of its global weight.
		answer = append(answer, int64(weightedHigh-weightedLow-q[1]*(plainHigh-plainLow)))
	}
	return answer
}
