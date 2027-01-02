// Time: O(n + m + 4^(T / 10)), where T is maxTime
// Space: O(n + m)
// Topic: Graph, Backtracking, Shortest Path

func maximalPathQuality(values []int, edges [][]int, maxTime int) int {
	type road struct{ to, time int }
	roads := make([][]road, len(values))
	for _, e := range edges {
		roads[e[0]] = append(roads[e[0]], road{e[1], e[2]})
		roads[e[1]] = append(roads[e[1]], road{e[0], e[2]})
	}
	// A node on a round trip is at most maxTime/2 away, hence within maxTime/20 edges.
	back := make([]int, len(values))
	for v := 1; v < len(back); v++ {
		back[v] = maxTime + 1
	}
	for range maxTime / 20 {
		for _, e := range edges {
			back[e[0]] = min(back[e[0]], back[e[1]]+e[2])
			back[e[1]] = min(back[e[1]], back[e[0]]+e[2])
		}
	}
	visits := make([]int, len(values))
	best := 0
	var walk func(v, left, quality int)
	walk = func(v, left, quality int) {
		if visits[v] == 0 {
			quality += values[v]
		}
		visits[v]++
		// Every step keeps the way home affordable, so any stop yields a valid path.
		best = max(best, quality)
		for _, r := range roads[v] {
			if r.time+back[r.to] <= left {
				walk(r.to, left-r.time, quality)
			}
		}
		visits[v]--
	}
	walk(0, maxTime, 0)
	return best
}
