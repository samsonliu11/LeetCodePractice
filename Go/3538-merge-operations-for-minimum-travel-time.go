// Time: O(n * k^3)
// Space: O(n * k^2)
// Topic: Dynamic Programming, Prefix Sum

func minTravelTime(l int, n int, k int, position []int, time []int) int {
	const inf = 1 << 60
	prefix := make([]int, n+1)
	for i, t := range time {
		prefix[i+1] = prefix[i] + t
	}
	// best[i][own][used] is the least time to reach kept sign i after used merges, of which the
	// last own went into sign i and so determine its rate.
	best := make([][][]int, n)
	for i := range best {
		best[i] = make([][]int, k+1)
		for own := range best[i] {
			best[i][own] = make([]int, k+1)
			for used := range best[i][own] {
				best[i][own][used] = inf
			}
		}
	}
	best[0][0][0] = 0
	for i := range n - 1 {
		for own := 0; own <= min(k, i); own++ {
			rate := prefix[i+1] - prefix[i-own]
			for used := own; used <= k; used++ {
				spent := best[i][own][used]
				if spent == inf {
					continue
				}
				for skip := 0; used+skip <= k && i+skip+1 < n; skip++ {
					j := i + skip + 1
					cell := &best[j][skip][used+skip]
					*cell = min(*cell, spent+(position[j]-position[i])*rate)
				}
			}
		}
	}
	answer := inf
	for own := range best[n-1] {
		answer = min(answer, best[n-1][own][k])
	}
	return answer
}
