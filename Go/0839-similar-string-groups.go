// Time: O(n^2 * m)
// Space: O(n)
// Topic: String, Union-Find

func numSimilarGroups(strs []string) int {
	parent := make([]int, len(strs))
	for i := range parent {
		parent[i] = i
	}
	find := func(v int) int {
		for parent[v] != v {
			parent[v] = parent[parent[v]]
			v = parent[v]
		}
		return v
	}
	// Anagrams that differ in at most two places differ by one swap.
	similar := func(a, b string) bool {
		different := 0
		for i := range len(a) {
			if a[i] != b[i] {
				if different++; different > 2 {
					return false
				}
			}
		}
		return true
	}
	groups := len(strs)
	for i, a := range strs {
		for j := range i {
			x, y := find(i), find(j)
			if x != y && similar(a, strs[j]) {
				parent[x] = y
				groups--
			}
		}
	}
	return groups
}
