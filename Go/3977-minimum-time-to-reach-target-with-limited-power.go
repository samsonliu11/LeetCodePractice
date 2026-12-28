// Time: O(p * (n + e)), p = power
// Space: O(n * p + e)
// Topic: Graph, Shortest Path, Dynamic Programming

import "math"

func minTimeMaxPower(n int, edges [][]int, power int, cost []int, source int, target int) []int64 {
	const unreached = math.MaxInt64
	outgoing := make([][][]int, n)
	for _, e := range edges {
		outgoing[e[0]] = append(outgoing[e[0]], e)
	}
	times := make([]int64, (power+1)*n)
	for i := range times {
		times[i] = unreached
	}
	times[power*n+source] = 0
	answer := []int64{-1, -1}
	// Forwarding always spends power, so states resolve in order of decreasing power.
	for left := power; left >= 0; left-- {
		row := times[left*n : (left+1)*n]
		for u, now := range row {
			if now == unreached {
				continue
			}
			if u == target && (answer[0] < 0 || now < answer[0]) {
				answer[0], answer[1] = now, int64(left)
			}
			if cost[u] > left {
				continue
			}
			after := times[(left-cost[u])*n:]
			for _, e := range outgoing[u] {
				after[e[1]] = min(after[e[1]], now+int64(e[2]))
			}
		}
	}
	return answer
}
