// Time: O(n + q log n)
// Space: O(n)
// Topic: Sliding Window, Prefix Sum, Binary Search

import "sort"

func countKConstraintSubstrings(s string, k int, queries [][]int) []int64 {
	// first[r] is the smallest start of a valid substring ending at r, and valid sums their counts.
	first, valid := make([]int, len(s)), make([]int, len(s)+1)
	var counts [2]int
	left := 0
	for right := range len(s) {
		counts[s[right]-'0']++
		for min(counts[0], counts[1]) > k {
			counts[s[left]-'0']--
			left++
		}
		first[right] = left
		valid[right+1] = valid[right] + right - left + 1
	}
	answer := make([]int64, len(queries))
	for i, query := range queries {
		from, to := query[0], query[1]
		// Ends before cut are limited by the query, later ones by the constraint.
		cut := max(from, min(to+1, sort.SearchInts(first, from+1)))
		size := cut - from
		answer[i] = int64(size*(size+1)/2 + valid[to+1] - valid[cut])
	}
	return answer
}
