// Time: O((n + e) * log e)
// Space: O(n + e)
// Topic: Graph, Topological Sort, Binary Search, Shortest Path

import (
	"math"
	"slices"
	"sort"
)

func findMaxPathScore(edges [][]int, online []bool, k int64) int {
	n := len(online)
	indegree, outgoing := make([]int, n), make([][]int, n)
	for i, e := range edges {
		indegree[e[1]]++
		outgoing[e[0]] = append(outgoing[e[0]], i)
	}
	var queue []int
	for v, degree := range indegree {
		if degree == 0 {
			queue = append(queue, v)
		}
	}
	// usable holds the edges between online nodes, ordered by the topological rank of their source.
	usable := make([][]int, 0, len(edges))
	costs := make([]int, 0, len(edges))
	for head := 0; head < len(queue); head++ {
		for _, i := range outgoing[queue[head]] {
			e := edges[i]
			if indegree[e[1]]--; indegree[e[1]] == 0 {
				queue = append(queue, e[1])
			}
			if online[e[0]] && online[e[1]] {
				usable = append(usable, e)
				costs = append(costs, e[2])
			}
		}
	}

	const unreachable = math.MaxInt / 2
	total := make([]int, n)
	affordable := func(lowest int) bool {
		for v := range total {
			total[v] = unreachable
		}
		total[0] = 0
		for _, e := range usable {
			if e[2] >= lowest {
				total[e[1]] = min(total[e[1]], total[e[0]]+e[2])
			}
		}
		return total[n-1] <= int(k)
	}
	slices.Sort(costs)
	costs = slices.Compact(costs)
	count := sort.Search(len(costs), func(i int) bool { return !affordable(costs[i]) })
	if count == 0 {
		return -1
	}
	return costs[count-1]
}
