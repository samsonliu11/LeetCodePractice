// Time: O(n + e)
// Space: O(n)
// Topic: Graph, Greedy, Enumeration

func maximumScore(scores []int, edges [][]int) int {
	// Three best neighbors suffice: at most two of them are excluded below.
	top := make([][3]int, len(scores))
	for i := range top {
		top[i] = [3]int{-1, -1, -1}
	}
	insert := func(v, u int) {
		for i, held := range top[v] {
			if held < 0 || scores[u] > scores[held] {
				top[v][i], u = u, held
			}
			if u < 0 {
				return
			}
		}
	}
	for _, e := range edges {
		insert(e[0], e[1])
		insert(e[1], e[0])
	}
	best := -1
	for _, e := range edges {
		b, c := e[0], e[1]
		for _, a := range top[b] {
			if a < 0 || a == c {
				continue
			}
			for _, d := range top[c] {
				if d >= 0 && d != b && d != a {
					best = max(best, scores[a]+scores[b]+scores[c]+scores[d])
				}
			}
		}
	}
	return best
}
