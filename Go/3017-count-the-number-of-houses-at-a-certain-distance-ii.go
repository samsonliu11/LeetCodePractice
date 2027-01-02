// Time: O(n)
// Space: O(n)
// Topic: Graph, Prefix Sum, Math

func countOfPairs(n int, x int, y int) []int64 {
	if x > y {
		x, y = y, x
	}
	// change[d] holds the difference between the pair counts at distances d+1 and d.
	change := make([]int64, n+1)
	add := func(low, high int) {
		if low <= high {
			change[low-1] += 2
			change[high] -= 2
		}
	}
	for i := 1; i <= n; i++ {
		// Count partners j > i; via is the cost of reaching y through the extra street.
		via := max(x-i, i-x) + 1
		if via >= y-i {
			add(1, n-i)
			continue
		}
		add(via, via+n-y)
		// Before y, walking directly wins up to middle and coming back from y wins after it.
		middle := (via + y + i) / 2
		add(1, middle-i)
		add(via+1, via+y-middle-1)
	}
	for d := 1; d < n; d++ {
		change[d] += change[d-1]
	}
	return change[:n]
}
