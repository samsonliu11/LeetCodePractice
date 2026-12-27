// Time: O(n * L), where L <= 26 is the word length
// Space: O(n * L)
// Topic: Union Find, Bitmask, Hash Table

func groupStrings(words []string) []int {
	parent, size := make([]int, len(words)), make([]int, len(words))
	for i := range parent {
		parent[i], size[i] = i, 1
	}
	var root func(i int) int
	root = func(i int) int {
		if parent[i] != i {
			parent[i] = root(parent[i])
		}
		return parent[i]
	}
	groups, largest := len(words), 1
	join := func(a, b int) {
		if a, b = root(a), root(b); a != b {
			parent[b] = a
			size[a] += size[b]
			largest = max(largest, size[a])
			groups--
		}
	}
	sets, owner := make([]int, len(words)), make(map[int]int, len(words))
	for i, word := range words {
		for _, c := range word {
			sets[i] |= 1 << (c - 'a')
		}
		owner[sets[i]] = i
	}
	// Words that agree after removing one letter each are replacements (or copies) of each other.
	shortened := make(map[int]int, len(words))
	for i, set := range sets {
		for left := set; left > 0; left &= left - 1 {
			rest := set &^ (left & -left)
			if j, found := owner[rest]; found {
				join(i, j)
			}
			if j, found := shortened[rest]; found {
				join(i, j)
			} else {
				shortened[rest] = i
			}
		}
	}
	return []int{groups, largest}
}
