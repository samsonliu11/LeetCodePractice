// Time: O(m log log m + n log m), m = max(nums)
// Space: O(m)
// Topic: Math, Graph, Union-Find

import "slices"

func largestComponentSize(nums []int) int {
	limit := slices.Max(nums)
	factor := make([]int32, limit+1)
	parent := make([]int32, limit+1)
	for i := range parent {
		parent[i] = int32(i)
	}
	for p := 2; p <= limit; p++ {
		if factor[p] == 0 {
			for m := p; m <= limit; m += p {
				if factor[m] == 0 {
					factor[m] = int32(p)
				}
			}
		}
	}
	find := func(v int32) int32 {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}

	// Primes are the union-find nodes; a number joins all of its prime factors.
	for _, x := range nums {
		root := find(factor[x])
		for x > 1 {
			p := int(factor[x])
			parent[find(int32(p))] = root
			for x%p == 0 {
				x /= p
			}
		}
	}
	size := make([]int, limit+1)
	best := 1
	for _, x := range nums {
		if x > 1 {
			root := find(factor[x])
			size[root]++
			best = max(best, size[root])
		}
	}
	return best
}
