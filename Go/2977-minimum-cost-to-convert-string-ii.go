// Time: O(c^3 + total + n * l), c = distinct strings, l = longest original
// Space: O(c^2 + total + n), total = length of all rules
// Topic: String, Trie, Graph, Shortest Path, Dynamic Programming

import "math"

func minimumCost(source string, target string, original []string, changed []string, cost []int) int64 {
	const unreachable = math.MaxInt64 / 4
	type node struct {
		child [26]int32
		id    int32
	}
	trie := []node{{id: -1}}
	words := 0
	insert := func(word string) int32 {
		at := int32(0)
		for i := range len(word) {
			next := trie[at].child[word[i]-'a']
			if next == 0 {
				next = int32(len(trie))
				trie[at].child[word[i]-'a'] = next
				trie = append(trie, node{id: -1})
			}
			at = next
		}
		if trie[at].id < 0 {
			trie[at].id = int32(words)
			words++
		}
		return trie[at].id
	}
	from, to := make([]int32, len(cost)), make([]int32, len(cost))
	for i := range cost {
		from[i], to[i] = insert(original[i]), insert(changed[i])
	}
	distance := make([][]int64, words)
	for i := range distance {
		distance[i] = make([]int64, words)
		for j := range distance[i] {
			distance[i][j] = unreachable
		}
		distance[i][i] = 0
	}
	for i, c := range cost {
		distance[from[i]][to[i]] = min(distance[from[i]][to[i]], int64(c))
	}
	for k, through := range distance {
		for _, row := range distance {
			if row[k] == unreachable {
				continue
			}
			for j, d := range through {
				row[j] = min(row[j], row[k]+d)
			}
		}
	}

	// best[i] converts the suffixes that start at i; two walks through the trie find the rules.
	n := len(source)
	best := make([]int64, n+1)
	for i := n - 1; i >= 0; i-- {
		best[i] = unreachable
		if source[i] == target[i] {
			best[i] = best[i+1]
		}
		a, b := int32(0), int32(0)
		for j := i; j < n; j++ {
			a, b = trie[a].child[source[j]-'a'], trie[b].child[target[j]-'a']
			if a == 0 || b == 0 {
				break
			}
			if x, y := trie[a].id, trie[b].id; x >= 0 && y >= 0 {
				best[i] = min(best[i], distance[x][y]+best[j+1])
			}
		}
	}
	if best[0] >= unreachable {
		return -1
	}
	return best[0]
}
