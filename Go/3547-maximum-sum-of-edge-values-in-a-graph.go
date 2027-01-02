// Time: O(1)
// Space: O(1)
// Topic: Graph, Greedy, Math

func maxScore(n int, edges [][]int) int64 {
	// The graph is one path or cycle. Growing it outwards from n, each next value joins the end
	// with the larger value, so the edges are n(n-1) and i(i+2) for i = 1..n-2.
	m := int64(n)
	score := m*(m-1) + (m-2)*(m-1)*(2*m-3)/6 + (m-2)*(m-1)
	if len(edges) == n {
		// A cycle also joins the two ends, which hold 1 and 2.
		score += 2
	}
	return score
}
