// Time: O(N) expected, where N is the total length of all paths
// Space: O(L), where L is the length of the shortest path
// Topic: Suffix Automaton, String, Hash Table

import (
	"maps"
	"slices"
)

func longestCommonSubpath(n int, paths [][]int) int {
	shortest := slices.MinFunc(paths, func(a, b []int) int { return len(a) - len(b) })
	type state struct {
		length, link int
		next         map[int]int
	}
	// The automaton of the shortest path recognizes exactly its subpaths.
	states := []state{{0, -1, map[int]int{}}}
	last := 0
	for _, city := range shortest {
		current := len(states)
		states = append(states, state{states[last].length + 1, 0, map[int]int{}})
		p := last
		for ; p >= 0; p = states[p].link {
			if _, found := states[p].next[city]; found {
				break
			}
			states[p].next[city] = current
		}
		if p >= 0 {
			q := states[p].next[city]
			if states[p].length+1 < states[q].length {
				clone := len(states)
				states = append(states, state{states[p].length + 1, states[q].link, maps.Clone(states[q].next)})
				for ; p >= 0 && states[p].next[city] == q; p = states[p].link {
					states[p].next[city] = clone
				}
				states[q].link = clone
				q = clone
			}
			states[current].link = q
		}
		last = current
	}
	order := make([]int, len(states))
	shared := make([]int, len(states))
	for i := range order {
		order[i], shared[i] = i, states[i].length
	}
	slices.SortFunc(order, func(a, b int) int { return states[b].length - states[a].length })

	// Each path reports its longest match per state. All automata passes together cost O(N),
	// because no path is shorter than the one that defines the states.
	matched := make([]int, len(states))
	for _, path := range paths {
		clear(matched)
		at, length := 0, 0
		for _, city := range path {
			for {
				if to, found := states[at].next[city]; found {
					at = to
					length++
					break
				}
				if at == 0 {
					break
				}
				at = states[at].link
				length = states[at].length
			}
			matched[at] = max(matched[at], length)
		}
		for _, i := range order {
			if link := states[i].link; link >= 0 && matched[i] > 0 {
				matched[link] = states[link].length
			}
			shared[i] = min(shared[i], matched[i])
		}
	}
	return slices.Max(shared)
}
