// Time: O(n * L^2 + A), where L is the longest word and A the size of the answer
// Space: O(W + A), where W is the total dictionary size
// Topic: Backtracking, Dynamic Programming, Hash Table, String

import "strings"

func wordBreak(s string, wordDict []string) []string {
	words, longest := make(map[string]bool, len(wordDict)), 0
	for _, word := range wordDict {
		words[word] = true
		longest = max(longest, len(word))
	}
	// solvable[i] tells whether s[i:] can be split, which keeps the search free of dead ends.
	solvable := make([]bool, len(s)+1)
	solvable[len(s)] = true
	for i := len(s) - 1; i >= 0; i-- {
		for j := i + 1; j <= min(len(s), i+longest) && !solvable[i]; j++ {
			solvable[i] = solvable[j] && words[s[i:j]]
		}
	}
	var sentences []string
	var chosen []string
	var extend func(i int)
	extend = func(i int) {
		if i == len(s) {
			sentences = append(sentences, strings.Join(chosen, " "))
			return
		}
		for j := i + 1; j <= min(len(s), i+longest); j++ {
			if solvable[j] && words[s[i:j]] {
				chosen = append(chosen, s[i:j])
				extend(j)
				chosen = chosen[:len(chosen)-1]
			}
		}
	}
	if solvable[0] {
		extend(0)
	}
	return sentences
}
