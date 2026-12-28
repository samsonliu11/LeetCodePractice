// Time: O(10n)
// Space: O(2^10)
// Topic: String, Bit Manipulation, Prefix Sum, Hash Table

func longestAwesome(s string) int {
	// first[mask] is the shortest prefix whose digits with odd counts are exactly mask.
	var first [1 << 10]int
	for mask := range first {
		first[mask] = len(s)
	}
	first[0] = 0
	best, mask := 0, 0
	for i := range len(s) {
		mask ^= 1 << (s[i] - '0')
		best = max(best, i+1-first[mask])
		// One digit may stay unpaired in the middle.
		for digit := range 10 {
			best = max(best, i+1-first[mask^1<<digit])
		}
		first[mask] = min(first[mask], i+1)
	}
	return best
}
