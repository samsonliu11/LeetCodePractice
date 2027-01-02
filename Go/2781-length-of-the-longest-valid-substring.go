// Time: O((n + f) * L) expected, where f is the number of forbidden strings and L their length
// Space: O(f)
// Topic: Sliding Window, Hash Table, String

func longestValidSubstring(word string, forbidden []string) int {
	// Letters take 5 bits and are never 0, so codes of different lengths stay distinct.
	blocked := make(map[uint64]struct{}, len(forbidden))
	longest := 0
	for _, text := range forbidden {
		code := uint64(0)
		for i := len(text) - 1; i >= 0; i-- {
			code = code<<5 | uint64(text[i]-'a'+1)
		}
		blocked[code] = struct{}{}
		longest = max(longest, len(text))
	}
	best, right := 0, len(word)
	// word[left:right] is the longest valid substring starting at left.
	for left := len(word) - 1; left >= 0; left-- {
		code := uint64(0)
		for size := 1; size <= longest && left+size <= right; size++ {
			code |= uint64(word[left+size-1]-'a'+1) << (5 * (size - 1))
			if _, found := blocked[code]; found {
				right = left + size - 1
			}
		}
		best = max(best, right-left)
	}
	return best
}
