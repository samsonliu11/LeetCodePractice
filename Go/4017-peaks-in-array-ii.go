// Time: O(n + q log n)
// Space: O(n)
// Topic: Array, Segment Tree, Combinatorics

import "slices"

func countOfPeaks(nums []int, queries [][]int) []int64 {
	n := len(nums)
	// sum adds p * (p - previous peak) over all peaks but the first; first is 0 without peaks.
	type node struct{ first, last, sum int }
	join := func(a, b node) node {
		if a.first == 0 {
			return b
		}
		if b.first == 0 {
			return a
		}
		return node{a.first, b.last, a.sum + b.sum + b.first*(b.first-a.last)}
	}
	leaves := 1
	for leaves < n {
		leaves *= 2
	}
	tree, values := make([]node, 2*leaves), slices.Clone(nums)
	leaf := func(i int) node {
		if values[i] > values[i-1] && values[i] > values[i+1] {
			return node{i, i, 0}
		}
		return node{}
	}
	for i := 1; i < n-1; i++ {
		tree[leaves+i] = leaf(i)
	}
	for i := leaves - 1; i > 0; i-- {
		tree[i] = join(tree[2*i], tree[2*i+1])
	}

	answer := []int64{}
	for _, q := range queries {
		if q[0] == 2 {
			values[q[1]] = q[2]
			for i := max(q[1]-1, 1); i <= min(q[1]+1, n-2); i++ {
				now := leaf(i)
				if at := leaves + i; tree[at] != now {
					tree[at] = now
					for at /= 2; at > 0; at /= 2 {
						tree[at] = join(tree[2*at], tree[2*at+1])
					}
				}
			}
			continue
		}
		left, right := q[1], q[2]
		var before, after node
		for low, high := left+1+leaves, right+leaves; low < high; low, high = low/2, high/2 {
			if low%2 == 1 {
				before = join(before, tree[low])
				low++
			}
			if high%2 == 1 {
				high--
				after = join(tree[high], after)
			}
		}
		// Peak p is the first one inside (i, j) for i in [previous, p) and j in (p, right].
		count := 0
		if all := join(before, after); all.first > 0 {
			count = right*(all.last-left) - all.sum - all.first*(all.first-left)
		}
		answer = append(answer, int64(count))
	}
	return answer
}
