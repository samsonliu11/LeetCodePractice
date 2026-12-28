// Time: O(n log n)
// Space: O(n)
// Topic: Array, Dynamic Programming, Monotonic Stack, Sorting

import (
	"cmp"
	"slices"
)

func oddEvenJumps(arr []int) int {
	n := len(arr)
	order, stack := make([]int, n), make([]int, 0, n)
	for i := range order {
		order[i] = i
	}
	// In order of preference, the target of i is the next index that lies to its right.
	targets := func(compare func(a, b int) int) []int {
		slices.SortFunc(order, compare)
		target := make([]int, n)
		stack = stack[:0]
		for _, i := range order {
			for len(stack) > 0 && stack[len(stack)-1] < i {
				target[stack[len(stack)-1]] = i
				stack = stack[:len(stack)-1]
			}
			stack = append(stack, i)
		}
		return target
	}
	up := targets(func(a, b int) int { return cmp.Or(arr[a]-arr[b], a-b) })
	down := targets(func(a, b int) int { return cmp.Or(arr[b]-arr[a], a-b) })

	// Target 0 means there is no jump, and index 0 is never good as a target.
	odd, even := make([]bool, n), make([]bool, n)
	odd[n-1], even[n-1] = true, true
	good := 1
	for i := n - 2; i >= 0; i-- {
		odd[i] = up[i] > 0 && even[up[i]]
		even[i] = down[i] > 0 && odd[down[i]]
		if odd[i] {
			good++
		}
	}
	return good
}
