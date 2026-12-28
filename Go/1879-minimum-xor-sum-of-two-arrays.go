// Time: O(n^3)
// Space: O(n)
// Topic: Graph, Bipartite Matching

import "math"

func minimumXORSum(nums1 []int, nums2 []int) int {
	n := len(nums1)
	// Hungarian algorithm: potentials keep every reduced cost non-negative.
	rowPotential, colPotential := make([]int, n+1), make([]int, n+1)
	owner, before := make([]int, n+1), make([]int, n+1)
	slack, used := make([]int, n+1), make([]bool, n+1)
	for row := 1; row <= n; row++ {
		for j := range slack {
			slack[j], used[j] = math.MaxInt, false
		}
		owner[0] = row
		col := 0
		for owner[col] != 0 {
			used[col] = true
			current, delta, next := owner[col], math.MaxInt, 0
			for j := 1; j <= n; j++ {
				if used[j] {
					continue
				}
				if cost := (nums1[current-1] ^ nums2[j-1]) - rowPotential[current] - colPotential[j]; cost < slack[j] {
					slack[j], before[j] = cost, col
				}
				if slack[j] < delta {
					delta, next = slack[j], j
				}
			}
			for j := range used {
				if used[j] {
					rowPotential[owner[j]] += delta
					colPotential[j] -= delta
				} else {
					slack[j] -= delta
				}
			}
			col = next
		}
		for col != 0 {
			owner[col] = owner[before[col]]
			col = before[col]
		}
	}
	total := 0
	for j := 1; j <= n; j++ {
		total += nums1[owner[j]-1] ^ nums2[j-1]
	}
	return total
}
