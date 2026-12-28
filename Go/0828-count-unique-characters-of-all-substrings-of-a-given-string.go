// Time: O(n)
// Space: O(1)
// Topic: String, Hash Table, Counting

func uniqueLetterString(s string) int {
	// latest and earlier are the last two 1-based positions of a letter, whose current
	// contribution to substrings ending here is latest - earlier.
	var latest, earlier [26]int
	total, ending := 0, 0
	for i := range len(s) {
		c := s[i] - 'A'
		ending += i + 1 - latest[c] - (latest[c] - earlier[c])
		earlier[c], latest[c] = latest[c], i+1
		total += ending
	}
	return total
}
