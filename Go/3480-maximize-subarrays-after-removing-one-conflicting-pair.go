// Time: O(n + m), m = conflictingPairs.length
// Space: O(n)
// Topic: Array, Prefix Maximum, Enumeration

func maxSubarrays(n int, conflictingPairs [][]int) int64 {
	// For every right end the two largest left ends of pairs that finish there.
	top := make([][2]int, n+1)
	push := func(best *[2]int, left int) {
		if left > best[0] {
			best[0], best[1] = left, best[0]
		} else if left > best[1] {
			best[1] = left
		}
	}
	for _, pair := range conflictingPairs {
		push(&top[max(pair[0], pair[1])], min(pair[0], pair[1]))
	}
	total, best := 0, 0
	gain := make([]int, n+1)
	var highest [2]int
	for right := 1; right <= n; right++ {
		push(&highest, top[right][0])
		push(&highest, top[right][1])
		// Subarrays have to start behind the highest left end. Without its pair the next one
		// counts; two pairs with the same left end gain nothing.
		total += right - highest[0]
		gain[highest[0]] += highest[0] - highest[1]
		best = max(best, gain[highest[0]])
	}
	return int64(total + best)
}
