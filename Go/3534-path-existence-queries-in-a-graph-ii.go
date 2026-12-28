// Time: O((n + q) log n)
// Space: O(n log n)
// Topic: Graph, Binary Lifting, Two Pointers, Sorting

import (
	"math/bits"
	"slices"
)

func pathExistenceQueries(n int, nums []int, maxDiff int, queries [][]int) []int {
	order, position := make([]int, n), make([]int, n)
	for i := range order {
		order[i] = i
	}
	slices.SortFunc(order, func(a, b int) int { return nums[a] - nums[b] })
	for i, v := range order {
		position[v] = i
	}
	// jump[k][i] is the farthest sorted position reachable from i in 2^k steps.
	jump := make([][]int32, bits.Len(uint(n)))
	for k := range jump {
		jump[k] = make([]int32, n)
	}
	for i, far := 0, 0; i < n; i++ {
		for far+1 < n && nums[order[far+1]]-nums[order[i]] <= maxDiff {
			far++
		}
		jump[0][i] = int32(far)
	}
	for k := 1; k < len(jump); k++ {
		for i, middle := range jump[k-1] {
			jump[k][i] = jump[k-1][middle]
		}
	}

	answer := make([]int, len(queries))
	for q, query := range queries {
		low, high := position[query[0]], position[query[1]]
		if low > high {
			low, high = high, low
		}
		if low == high {
			continue
		}
		steps := 1
		for k := len(jump) - 1; k >= 0; k-- {
			if to := int(jump[k][low]); to < high {
				low = to
				steps += 1 << k
			}
		}
		if int(jump[0][low]) < high {
			steps = -1
		}
		answer[q] = steps
	}
	return answer
}
