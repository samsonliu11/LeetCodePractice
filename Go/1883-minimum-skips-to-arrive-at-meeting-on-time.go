// Time: O(n^2)
// Space: O(n)
// Topic: Array, Dynamic Programming

import "math"

func minSkips(dist []int, speed int, hoursBefore int) int {
	// earliest[s] is the arrival time after s skips in units of 1/speed hours, which stay exact.
	n := len(dist)
	earliest := make([]int, n)
	for i, d := range dist {
		for s := min(i, n-1); s >= 0; s-- {
			rested := math.MaxInt
			if s < i || i == 0 {
				rested = (earliest[s] + speed - 1) / speed * speed
			}
			if s > 0 {
				rested = min(rested, earliest[s-1])
			}
			earliest[s] = rested + d
		}
	}
	for s, time := range earliest {
		if time <= hoursBefore*speed {
			return s
		}
	}
	return -1
}
