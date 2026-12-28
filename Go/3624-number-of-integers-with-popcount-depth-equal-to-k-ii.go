// Time: O((n + q) log n)
// Space: O(n)
// Topic: Array, Bit Manipulation, Binary Indexed Tree

import "math/bits"

func popcountDepth(nums []int64, queries [][]int64) []int {
	const depths = 6
	var small [65]int
	for x := 2; x < len(small); x++ {
		small[x] = small[bits.OnesCount(uint(x))] + 1
	}
	depthOf := func(x int64) int {
		if x == 1 {
			return 0
		}
		return small[bits.OnesCount64(uint64(x))] + 1
	}
	n := len(nums)
	depth := make([]int, n)
	tree := make([][depths]int32, n+1)
	for i, x := range nums {
		depth[i] = depthOf(x)
		tree[i+1][depth[i]]++
	}
	for i := 1; i <= n; i++ {
		if up := i + i&-i; up <= n {
			for d, count := range tree[i] {
				tree[up][d] += count
			}
		}
	}
	prefix := func(end, d int) int {
		sum := int32(0)
		for ; end > 0; end &= end - 1 {
			sum += tree[end][d]
		}
		return int(sum)
	}

	answer := []int{}
	for _, q := range queries {
		if q[0] == 1 {
			d := int(q[3])
			answer = append(answer, prefix(int(q[2])+1, d)-prefix(int(q[1]), d))
			continue
		}
		i, d := int(q[1]), depthOf(q[2])
		if d == depth[i] {
			continue
		}
		for at := i + 1; at <= n; at += at & -at {
			tree[at][depth[i]]--
			tree[at][d]++
		}
		depth[i] = d
	}
	return answer
}
