// Time: O(n * alpha(n))
// Space: O(n)
// Topic: Breadth-First Search, Union-Find

func minReverseOperations(n int, p int, banned []int, k int) []int {
	// next[i] leads to the first unvisited position >= i with the parity of i.
	next := make([]int, n+2)
	for i := range next {
		next[i] = i
	}
	find := func(i int) int {
		for next[i] != i {
			next[i] = next[next[i]]
			i = next[i]
		}
		return i
	}
	for _, b := range banned {
		next[b] = b + 2
	}
	next[p] = p + 2
	answer := make([]int, n)
	for i := range answer {
		answer[i] = -1
	}
	answer[p] = 0
	queue := make([]int, 1, n)
	queue[0] = p
	for head := 0; head < len(queue); head++ {
		i := queue[head]
		// A window starting at s sends i to 2s + k - 1 - i, so targets share one parity.
		low, high := max(i-k+1, 0), min(i, n-k)
		last := 2*high + k - 1 - i
		for to := find(2*low + k - 1 - i); to <= last; to = find(to) {
			answer[to] = answer[i] + 1
			next[to] = to + 2
			queue = append(queue, to)
		}
	}
	return answer
}
