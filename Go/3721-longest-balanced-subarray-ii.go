// Time: O(n log n)
// Space: O(n + v), v = max(nums)
// Topic: Array, Segment Tree

import "slices"

func longestBalanced(nums []int) int {
	n := len(nums)
	leaves := 1
	for leaves < n {
		leaves *= 2
	}
	// Position i weighs +1 or -1 if it holds the latest copy of an even or odd number, else 0.
	// The balance of [l, r] is then the weight of all positions from l on.
	type node struct{ sum, low, high int32 }
	tree := make([]node, 2*leaves)
	set := func(i int, weight int32) {
		i += leaves
		tree[i] = node{weight, weight, weight}
		for i /= 2; i > 0; i /= 2 {
			left, right := &tree[2*i], &tree[2*i+1]
			// low and high bound the sums of the suffixes that start inside the node.
			tree[i] = node{
				left.sum + right.sum,
				min(right.low, left.low+right.sum),
				max(right.high, left.high+right.sum),
			}
		}
	}
	last := make([]int, slices.Max(nums)+1)
	best := 0
	for r, x := range nums {
		if last[x] > 0 {
			set(last[x]-1, 0)
		}
		last[x] = r + 1
		set(r, int32(1-x%2*2))

		// Neighboring suffix sums differ by at most 1, so a range around 0 contains a 0.
		if root := tree[1]; root.low > 0 || root.high < 0 {
			continue
		}
		i, after := 1, int32(0)
		for i < leaves {
			right := tree[2*i+1]
			if left := tree[2*i]; left.low+right.sum+after <= 0 && left.high+right.sum+after >= 0 {
				after += right.sum
				i = 2 * i
			} else {
				i = 2*i + 1
			}
		}
		best = max(best, r-(i-leaves)+1)
	}
	return best
}
