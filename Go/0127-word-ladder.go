// Time: O(n * L) expected, where L is the word length
// Space: O(n * L)
// Topic: Breadth-First Search, Hash Table, String

func ladderLength(beginWord string, endWord string, wordList []string) int {
	// Letters take 5 bits and are never 0, so a zeroed field marks the changed position.
	encode := func(word string) uint64 {
		code := uint64(0)
		for i := range len(word) {
			code = code<<5 | uint64(word[i]-'a'+1)
		}
		return code
	}
	size, start := len(beginWord), len(wordList)
	codes := make([]uint64, start+1)
	finish := -1
	for i, word := range wordList {
		codes[i] = encode(word)
		if word == endWord {
			finish = i
		}
	}
	if finish < 0 {
		return 0
	}
	codes[start] = encode(beginWord)
	// Words that agree outside one position form a linked list; ids are stored plus one.
	first := make(map[uint64]int32, start*size)
	next := make([]int32, start*size)
	for i, code := range codes[:start] {
		for p := range size {
			key := code &^ (31 << (5 * p))
			next[i*size+p] = first[key]
			first[key] = int32(i + 1)
		}
	}
	length := make([]int, start+1)
	length[start] = 1
	queue := []int{start}
	for head := 0; head < len(queue); head++ {
		v := queue[head]
		for p := range size {
			key := codes[v] &^ (31 << (5 * p))
			for id := first[key]; id > 0; id = next[(int(id)-1)*size+p] {
				if u := int(id) - 1; length[u] == 0 {
					length[u] = length[v] + 1
					if u == finish {
						return length[u]
					}
					queue = append(queue, u)
				}
			}
			// The whole list has been reached, so later visits can skip it.
			delete(first, key)
		}
	}
	return 0
}
