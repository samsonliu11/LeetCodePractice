// Time: O(n + q)
// Space: O(n)
// Topic: Greedy, Graph

func shortestDistanceAfterQueries(n int, queries [][]int) []int {
	// next links the cities still on the shortest path; a bypassed city has next 0.
	next := make([]int, n)
	for v := range next {
		next[v] = v + 1
	}
	answer := make([]int, len(queries))
	length := n - 1
	for i, q := range queries {
		from, to := q[0], q[1]
		if next[from] != 0 && next[from] < to {
			for v := next[from]; v < to; {
				length--
				v, next[v] = next[v], 0
			}
			next[from] = to
		}
		answer[i] = length
	}
	return answer
}
