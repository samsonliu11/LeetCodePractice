// Time: O(n)
// Space: O(n)
// Topic: Graph, Topological Sort

func maximumInvitations(favorite []int) int {
	n := len(favorite)
	indegree := make([]int, n)
	for _, v := range favorite {
		indegree[v]++
	}
	// chain[v] is the longest path of admirers ending at v.
	chain := make([]int, n)
	queue := make([]int, 0, n)
	for v := range chain {
		chain[v] = 1
		if indegree[v] == 0 {
			queue = append(queue, v)
		}
	}
	for head := 0; head < len(queue); head++ {
		v := queue[head]
		next := favorite[v]
		chain[next] = max(chain[next], chain[v]+1)
		if indegree[next]--; indegree[next] == 0 {
			queue = append(queue, next)
		}
	}
	// One long cycle fills a table alone, while mutual pairs with their chains can share it.
	longest, paired := 0, 0
	for v := range favorite {
		if indegree[v] == 0 {
			continue
		}
		length, tails := 0, 0
		for u := v; indegree[u] != 0; u = favorite[u] {
			indegree[u] = 0
			length++
			tails += chain[u]
		}
		if length == 2 {
			paired += tails
		} else {
			longest = max(longest, length)
		}
	}
	return max(longest, paired)
}
