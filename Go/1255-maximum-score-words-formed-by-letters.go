// Time: O(2^n * 26)
// Space: O(n)
// Topic: Array, String, Backtracking, Counting

func maxScoreWords(words []string, letters []byte, score []int) int {
	var available [26]int
	for _, c := range letters {
		available[c-'a']++
	}
	needs, values := make([][26]int, len(words)), make([]int, len(words))
	for i, word := range words {
		for j := range len(word) {
			needs[i][word[j]-'a']++
			values[i] += score[word[j]-'a']
		}
	}
	var best func(i int, left [26]int) int
	best = func(i int, left [26]int) int {
		if i == len(words) {
			return 0
		}
		result := best(i+1, left)
		for c, need := range needs[i] {
			if left[c] -= need; left[c] < 0 {
				return result
			}
		}
		return max(result, values[i]+best(i+1, left))
	}
	return best(0, available)
}
