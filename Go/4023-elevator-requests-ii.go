// Time: O(m^2), where m is the number of requests
// Space: O(m)
// Topic: Dynamic Programming, Interval DP, Sorting

import "slices"

func elevatorRequests(n int, start int, requests []int) int64 {
	const inf = 1 << 60
	// Distances to the requests below and above the start, nearest first.
	down, up := []int{0}, []int{0}
	for _, floor := range requests {
		if floor < start {
			down = append(down, start-floor)
		} else if floor > start {
			up = append(up, floor-start)
		}
	}
	slices.Sort(down)
	slices.Sort(up)
	// The fulfilled requests are always the nearest i below and j above, and the elevator is at
	// one end of that range. Every second costs one penalty per request still open.
	low, high := make([]int, len(up)), make([]int, len(up))
	for i := range down {
		for j := range up {
			open := len(down) + len(up) - 2 - i - j
			atLow, atHigh := inf, inf
			if i == 0 && j == 0 {
				atLow, atHigh = 0, 0
			}
			if i > 0 {
				// low[j] and high[j] still describe i-1.
				atLow = min(low[j]+(down[i]-down[i-1])*(open+1), high[j]+(down[i]+up[j])*(open+1))
			}
			if j > 0 {
				atHigh = min(high[j-1]+(up[j]-up[j-1])*(open+1), low[j-1]+(down[i]+up[j])*(open+1))
			}
			low[j], high[j] = atLow, atHigh
		}
	}
	return int64(min(low[len(up)-1], high[len(up)-1]))
}
