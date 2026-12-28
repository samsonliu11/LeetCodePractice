// Time: O((n + q) log n)
// Space: O(n)
// Topic: Array, Binary Indexed Tree

import "slices"

func countOfPeaks(nums []int, queries [][]int) []int {
	n := len(nums)
	values, peak := slices.Clone(nums), make([]bool, n)
	tree := make([]int, n+1)
	prefix := func(end int) int {
		sum := 0
		for ; end > 0; end &= end - 1 {
			sum += tree[end]
		}
		return sum
	}
	refresh := func(i int) {
		if i <= 0 || i >= n-1 {
			return
		}
		now := values[i] > values[i-1] && values[i] > values[i+1]
		if now == peak[i] {
			return
		}
		peak[i] = now
		change := 1
		if !now {
			change = -1
		}
		for at := i + 1; at <= n; at += at & -at {
			tree[at] += change
		}
	}
	for i := range values {
		refresh(i)
	}
	answer := []int{}
	for _, q := range queries {
		if q[0] == 2 {
			values[q[1]] = q[2]
			for i := q[1] - 1; i <= q[1]+1; i++ {
				refresh(i)
			}
			continue
		}
		// The ends of the range cannot be peaks themselves.
		answer = append(answer, max(0, prefix(q[2])-prefix(q[1]+1)))
	}
	return answer
}
