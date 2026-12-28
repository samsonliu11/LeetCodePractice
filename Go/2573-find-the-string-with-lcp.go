// Time: O(n^2)
// Space: O(n)
// Topic: Matrix, String, Greedy

func findTheString(lcp [][]int) string {
	n := len(lcp)
	word := make([]byte, n)
	letter := byte('a')
	for i := range word {
		if word[i] > 0 {
			continue
		}
		if letter > 'z' {
			return ""
		}
		// The smallest new letter goes to every position that must match this one.
		for j := i; j < n; j++ {
			if lcp[i][j] > 0 {
				word[j] = letter
			}
		}
		if word[i] == 0 {
			return ""
		}
		letter++
	}
	// The word fixes the whole matrix, so compare each entry with its recurrence.
	for i, row := range lcp {
		for j, length := range row {
			want := 0
			if word[i] == word[j] {
				want = 1
				if i+1 < n && j+1 < n {
					want += lcp[i+1][j+1]
				}
			}
			if length != want {
				return ""
			}
		}
	}
	return string(word)
}
