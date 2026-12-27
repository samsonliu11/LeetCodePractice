// Time: O(n log n)
// Space: O(n)
// Topic: Segment Tree, Linked List, Simulation

import (
	"math"
	"slices"
)

func minimumPairRemoval(nums []int) int {
	n := len(nums)
	size := 1
	for size < n {
		size *= 2
	}
	// Leaf i of the tree holds the sum of element i and its successor, or the maximum if none.
	tree := make([]int, 2*size)
	for i := range tree {
		tree[i] = math.MaxInt
	}
	values := slices.Clone(nums)
	next, previous := make([]int, n), make([]int, n)
	descents := 0
	for i := range n {
		next[i], previous[i] = i+1, i-1
		if i+1 < n {
			tree[size+i] = nums[i] + nums[i+1]
			if nums[i] > nums[i+1] {
				descents++
			}
		}
	}
	for i := size - 1; i > 0; i-- {
		tree[i] = min(tree[2*i], tree[2*i+1])
	}
	refresh := func(i int) {
		at := size + i
		tree[at] = math.MaxInt
		if next[i] < n {
			tree[at] = values[i] + values[next[i]]
		}
		for at /= 2; at > 0; at /= 2 {
			tree[at] = min(tree[2*at], tree[2*at+1])
		}
	}
	// falls reports a descent between an element and its successor.
	falls := func(i int) int {
		if i >= 0 && next[i] < n && values[i] > values[next[i]] {
			return 1
		}
		return 0
	}
	operations := 0
	for descents > 0 {
		at := 1
		for at < size {
			at *= 2
			// Ties go to the leftmost pair.
			if tree[at] > tree[at+1] {
				at++
			}
		}
		left := at - size
		right, before := next[left], previous[left]
		descents -= falls(before) + falls(left) + falls(right)
		values[left] += values[right]
		next[left] = next[right]
		if next[left] < n {
			previous[next[left]] = left
		}
		next[right] = n
		refresh(right)
		refresh(left)
		if before >= 0 {
			refresh(before)
		}
		descents += falls(before) + falls(left)
		operations++
	}
	return operations
}
