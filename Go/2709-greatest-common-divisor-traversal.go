// Time: O(m log log m + n log m), m = max(nums)
// Space: O(m)
// Topic: Math, Graph, Union-Find

import "slices"

func canTraverseAllPairs(nums []int) bool {
	if len(nums) == 1 {
		return true
	}
	limit := slices.Max(nums)
	present := make([]bool, limit+1)
	for _, x := range nums {
		if x == 1 {
			return false
		}
		present[x] = true
	}
	parent := make([]int32, limit+1)
	for i := range parent {
		parent[i] = int32(i)
	}
	find := func(v int32) int32 {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}

	// Link every present multiple to its prime; equal values collapse into one node.
	composite := make([]bool, limit+1)
	for p := 2; p <= limit; p++ {
		if composite[p] {
			continue
		}
		for m := p; m <= limit; m += p {
			composite[m] = true
			if present[m] {
				parent[find(int32(m))] = find(int32(p))
			}
		}
	}
	root := find(int32(nums[0]))
	for _, x := range nums {
		if find(int32(x)) != root {
			return false
		}
	}
	return true
}
