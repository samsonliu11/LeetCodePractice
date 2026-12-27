// Time: O((n + q log n) * k)
// Space: O(nk)
// Topic: Segment Tree, Math

import "math/bits"

func resultArray(nums []int, k int, queries [][]int) []int {
	// count[x] is the number of non-empty prefixes of a segment whose product is x modulo k.
	type segment struct {
		product int32
		count   [5]int32
	}
	leaf := func(value int) segment {
		s := segment{product: int32(value % k)}
		s.count[s.product] = 1
		return s
	}
	join := func(a, b segment) segment {
		for x := range k {
			a.count[int(a.product)*x%k] += b.count[x]
		}
		a.product = a.product * b.product % int32(k)
		return a
	}
	size := 1 << bits.Len(uint(len(nums)-1))
	tree := make([]segment, 2*size)
	for i := range size {
		tree[size+i].product = int32(1 % k)
		if i < len(nums) {
			tree[size+i] = leaf(nums[i])
		}
	}
	for i := size - 1; i > 0; i-- {
		tree[i] = join(tree[2*i], tree[2*i+1])
	}
	result := make([]int, len(queries))
	for i, q := range queries {
		at := q[0] + size
		tree[at] = leaf(q[1])
		for at /= 2; at > 0; at /= 2 {
			tree[at] = join(tree[2*at], tree[2*at+1])
		}
		// Climbing from the start leaf meets the suffix segments from left to right.
		at = q[2] + size
		suffix := tree[at]
		for ; at > 1; at /= 2 {
			if at%2 == 0 {
				suffix = join(suffix, tree[at+1])
			}
		}
		result[i] = int(suffix.count[q[3]])
	}
	return result
}
