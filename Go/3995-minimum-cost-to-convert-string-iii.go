// Time: O(n * R), where R is the total length of the rules
// Space: O(n)
// Topic: Dynamic Programming, String Matching, String

import "strings"

func minCost(source string, target string, rules [][]string, costs []int) int {
	const inf = 1 << 60
	n := len(source)
	price := make([]int, len(rules))
	for i, rule := range rules {
		price[i] = costs[i] + strings.Count(rule[0], "*")
	}
	matches := func(pattern string, at int) bool {
		for j := range len(pattern) {
			if pattern[j] != '*' && pattern[j] != source[at+j] {
				return false
			}
		}
		return true
	}
	// Positions are used at most once, so the applied ranges are disjoint and see source itself.
	best := make([]int, n+1)
	for i := 1; i <= n; i++ {
		best[i] = inf
	}
	for i := range n {
		if best[i] == inf {
			continue
		}
		if source[i] == target[i] {
			best[i+1] = min(best[i+1], best[i])
		}
		for r, rule := range rules {
			end, cost := i+len(rule[0]), best[i]+price[r]
			if end <= n && cost < best[end] && target[i:end] == rule[1] && matches(rule[0], i) {
				best[end] = cost
			}
		}
	}
	if best[n] == inf {
		return -1
	}
	return best[n]
}
