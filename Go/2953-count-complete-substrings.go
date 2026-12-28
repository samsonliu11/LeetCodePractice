// Time: O(26n)
// Space: O(1)
// Topic: String, Sliding Window, Hash Table

func countCompleteSubstrings(word string, k int) int {
	total := 0
	for start := 0; start < len(word); {
		// Neighbors that are too far apart separate independent parts.
		end := start + 1
		for end < len(word) && max(word[end], word[end-1])-min(word[end], word[end-1]) <= 2 {
			end++
		}
		for letters := 1; letters <= 26 && letters*k <= end-start; letters++ {
			var counts [26]int
			// With letters*k characters, that many full letters leave no room for others.
			full := 0
			for i := start; i < end; i++ {
				c := word[i] - 'a'
				counts[c]++
				if counts[c] == k {
					full++
				} else if counts[c] == k+1 {
					full--
				}
				if i-start >= letters*k {
					c = word[i-letters*k] - 'a'
					counts[c]--
					if counts[c] == k {
						full++
					} else if counts[c] == k-1 {
						full--
					}
				}
				if full == letters {
					total++
				}
			}
		}
		start = end
	}
	return total
}
