// Time: O(n^2 * L + A), where L is the word length and A the size of the answer
// Space: O(n^2 + A)
// Topic: Breadth-First Search, Backtracking, String

import "slices"

func findLadders(beginWord string, endWord string, wordList []string) [][]string {
	words := append(slices.Clone(wordList), beginWord)
	start, finish := len(wordList), slices.Index(wordList, endWord)
	if finish < 0 {
		return nil
	}
	adjacent := make([][]int, len(words))
	for a := range words {
		for b := range a {
			changes := 0
			for i := range len(beginWord) {
				if words[a][i] != words[b][i] {
					changes++
				}
			}
			if changes == 1 {
				adjacent[a] = append(adjacent[a], b)
				adjacent[b] = append(adjacent[b], a)
			}
		}
	}
	// Distances to the target let the search from the start follow shortest paths only.
	steps := make([]int, len(words))
	steps[finish] = 1
	queue := []int{finish}
	for head := 0; head < len(queue); head++ {
		for _, u := range adjacent[queue[head]] {
			if steps[u] == 0 {
				steps[u] = steps[queue[head]] + 1
				queue = append(queue, u)
			}
		}
	}
	var ladders [][]string
	path := []string{beginWord}
	var climb func(v int)
	climb = func(v int) {
		if v == finish {
			ladders = append(ladders, slices.Clone(path))
			return
		}
		for _, u := range adjacent[v] {
			if steps[u] == steps[v]-1 {
				path = append(path, words[u])
				climb(u)
				path = path[:len(path)-1]
			}
		}
	}
	if steps[start] > 0 {
		climb(start)
	}
	return ladders
}
