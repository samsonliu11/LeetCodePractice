// Time: O(26 * (c + q)), c and q = total length of container and query words
// Space: O(c)
// Topic: String, Trie

func stringIndices(wordsContainer []string, wordsQuery []string) []int {
	// Children of a node in the reversed trie form a linked list, which keeps nodes small.
	type node struct {
		child, sibling, best int32
		letter               byte
	}
	trie := []node{{}}
	step := func(at int32, letter byte) int32 {
		next := trie[at].child
		for next > 0 && trie[next].letter != letter {
			next = trie[next].sibling
		}
		return next
	}
	for i, word := range wordsContainer {
		at := int32(0)
		for j := len(word); ; j-- {
			// Every node remembers the best word that passes through it.
			if len(word) < len(wordsContainer[trie[at].best]) {
				trie[at].best = int32(i)
			}
			if j == 0 {
				break
			}
			next := step(at, word[j-1])
			if next == 0 {
				next = int32(len(trie))
				trie = append(trie, node{0, trie[at].child, int32(i), word[j-1]})
				trie[at].child = next
			}
			at = next
		}
	}
	answer := make([]int, len(wordsQuery))
	for i, word := range wordsQuery {
		at := int32(0)
		for j := len(word) - 1; j >= 0; j-- {
			next := step(at, word[j])
			if next == 0 {
				break
			}
			at = next
		}
		answer[i] = int(trie[at].best)
	}
	return answer
}
