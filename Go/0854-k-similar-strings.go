// Time: O(s * c), s = reachable edge multisets, c = simple cycles through one letter
// Space: O(s)
// Topic: String, Graph, Backtracking, Memoization

func kSimilarity(s1 string, s2 string) int {
	const letters = 6
	type graph [letters][letters]int8
	// A misplaced letter is an edge from its value to the wanted one. A cycle of c edges takes
	// c-1 swaps, so the answer is the number of edges minus the largest number of cycles.
	var g graph
	swaps := 0
	for i := range len(s1) {
		if s1[i] != s2[i] {
			g[s1[i]-'a'][s2[i]-'a']++
			swaps++
		}
	}
	// Splitting off a pair of opposite edges never costs a cycle.
	for a := range letters {
		for b := range a {
			pairs := min(g[a][b], g[b][a])
			g[a][b] -= pairs
			g[b][a] -= pairs
			swaps -= int(pairs)
		}
	}

	memo := map[graph]int{}
	var cycles func(g graph) int
	cycles = func(g graph) int {
		if known, found := memo[g]; found {
			return known
		}
		start := 0
		for start < letters && g[start] == [letters]int8{} {
			start++
		}
		best := 0
		if start < letters {
			first := 0
			for g[start][first] == 0 {
				first++
			}
			// The chosen edge lies on some cycle; try every way to close it.
			rest := g
			rest[start][first]--
			var close func(at, visited int)
			close = func(at, visited int) {
				if at == start {
					best = max(best, 1+cycles(rest))
					return
				}
				for to := range letters {
					if rest[at][to] > 0 && visited>>to&1 == 0 {
						rest[at][to]--
						close(to, visited|1<<to)
						rest[at][to]++
					}
				}
			}
			close(first, 1<<first)
		}
		memo[g] = best
		return best
	}
	return swaps - cycles(g)
}
