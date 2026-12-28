// Time: O(n log n + e log e + q * (n + e))
// Space: O(n + e)
// Topic: Graph, Two Pointers, Sorting

import "slices"

func countPairs(n int, edges [][]int, queries []int) []int {
	degree := make([]int, n)
	joined := make([]int, len(edges))
	for i, e := range edges {
		a, b := min(e[0], e[1])-1, max(e[0], e[1])-1
		degree[a]++
		degree[b]++
		joined[i] = a*n + b
	}
	ordered := slices.Clone(degree)
	slices.Sort(ordered)
	slices.Sort(joined)

	answers := make([]int, len(queries))
	for q, limit := range queries {
		count := 0
		for low, high := 0, n-1; low < high; {
			if ordered[low]+ordered[high] > limit {
				count += high - low
				high--
			} else {
				low++
			}
		}
		// Edges between a and b were counted twice; drop the pairs that only pass because of it.
		for start, end := 0, 0; start < len(joined); start = end {
			for end < len(joined) && joined[end] == joined[start] {
				end++
			}
			sum := degree[joined[start]/n] + degree[joined[start]%n]
			if sum > limit && sum-(end-start) <= limit {
				count--
			}
		}
		answers[q] = count
	}
	return answers
}
