// Time: O(n)
// Space: O(1)
// Topic: String, Hash Table, Counting

func appealSum(s string) int64 {
	var last [26]int
	total, ending := 0, 0
	for i := range len(s) {
		c := s[i] - 'a'
		// The letter is new to the substrings that start after its previous copy.
		ending += i + 1 - last[c]
		last[c] = i + 1
		total += ending
	}
	return int64(total)
}
