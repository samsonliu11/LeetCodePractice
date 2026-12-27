// Time: O(n * c), where c = 26 is the alphabet size
// Space: O(n)
// Topic: Tree, Bit Manipulation, Hash Table

func countPalindromePaths(parent []int, s string) int64 {
	n := len(parent)
	children := make([][]int, n)
	for v := 1; v < n; v++ {
		children[parent[v]] = append(children[parent[v]], v)
	}
	// parity[v] records which letters occur an odd number of times between the root and v.
	parity := make([]int, n)
	seen := make(map[int]int, n)
	pairs := 0
	stack := []int{0}
	for len(stack) > 0 {
		v := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		if v > 0 {
			parity[v] = parity[parent[v]] ^ 1<<(s[v]-'a')
		}
		pairs += seen[parity[v]]
		for letter := range 26 {
			pairs += seen[parity[v]^1<<letter]
		}
		seen[parity[v]]++
		stack = append(stack, children[v]...)
	}
	return int64(pairs)
}
