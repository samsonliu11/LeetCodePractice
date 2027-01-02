// Time: O(A * S + B * A^2 * 2^A), where S is the total word length, A the alphabet size and B the number of nodes above two or more words
// Space: O(n + 2^A)
// Topic: Trie, Bitmask, Dynamic Programming

import (
	"math/bits"
	"slices"
)

func minInversions(words []string, target []int) int {
	const letters = 10
	var best [1 << letters]int
	spare := make([]int, len(words))
	total := 0
	// group holds the words below one node, ordered by their position in target.
	var visit func(group []int, depth int)
	visit = func(group []int, depth int) {
		if len(group) < 2 {
			return
		}
		// before[x][y] counts the inversions caused by placing child x ahead of child y.
		var before [letters][letters]int
		var size [letters]int
		for i, id := range group {
			if len(words[id]) == depth {
				// The node itself comes first, ahead of everything below it.
				total += i
				continue
			}
			x := words[id][depth] - 'a'
			for y, seen := range size {
				before[x][y] += seen
			}
			size[x]++
		}
		children := make([]int, 0, letters)
		var start [letters]int
		end := 0
		for x, s := range size {
			if s > 0 {
				children = append(children, x)
				start[x] = end
				end += s
			}
		}
		// Choose the order of the children one at a time, by the set already placed.
		for set := 1; set < 1<<len(children); set++ {
			best[set] = 1 << 60
			for rest := set; rest != 0; rest &= rest - 1 {
				last := bits.TrailingZeros(uint(rest))
				cost := best[set&^(1<<last)]
				for others := set &^ (1 << last); others != 0; others &= others - 1 {
					cost += before[children[bits.TrailingZeros(uint(others))]][children[last]]
				}
				best[set] = min(best[set], cost)
			}
		}
		total += best[1<<len(children)-1]
		// Split the group by child in place, keeping the order within each part.
		copy(spare, group)
		for _, id := range spare[:len(group)] {
			if len(words[id]) > depth {
				x := words[id][depth] - 'a'
				group[start[x]] = id
				start[x]++
			}
		}
		for _, x := range children {
			visit(group[start[x]-size[x]:start[x]], depth+1)
		}
	}
	visit(slices.Clone(target), 0)
	return total
}
