// Time: O(m^2), m = requests.length
// Space: O(m)
// Topic: Array, Dynamic Programming, Sorting

import (
	"math"
	"slices"
)

func elevatorRequests(n int, start int, requests [][]int) int64 {
	ordered := slices.Clone(requests)
	slices.SortFunc(ordered, func(a, b []int) int { return a[1] - b[1] })
	m := len(ordered)
	serve := func(time, from int, request []int) int {
		return max(request[0], time+max(from-request[1], request[1]-from))
	}
	// After its last stop at a floor the elevator stays on one side of it, so by last stops the
	// requests end from the outside in. With count requests left, starting at i, low[i] is the
	// earliest time of standing at the one just below them and high[i] at the one just above.
	const never = math.MaxInt / 2
	low, high := make([]int, m+1), make([]int, m+1)
	for i := range low {
		low[i], high[i] = never, never
	}
	low[1] = serve(0, start, ordered[0])
	high[0] = serve(0, start, ordered[m-1])
	for count := m - 1; count > 0; count-- {
		nextLow, nextHigh := make([]int, m+1), make([]int, m+1)
		for i := range nextLow {
			nextLow[i], nextHigh[i] = never, never
		}
		for i := 0; i+count <= m; i++ {
			first, last := ordered[i], ordered[i+count-1]
			if i > 0 {
				floor := ordered[i-1][1]
				nextLow[i+1] = min(nextLow[i+1], serve(low[i], floor, first))
				nextHigh[i] = min(nextHigh[i], serve(low[i], floor, last))
			}
			if i+count < m {
				floor := ordered[i+count][1]
				nextLow[i+1] = min(nextLow[i+1], serve(high[i], floor, first))
				nextHigh[i] = min(nextHigh[i], serve(high[i], floor, last))
			}
		}
		low, high = nextLow, nextHigh
	}
	return int64(min(slices.Min(low), slices.Min(high)))
}
