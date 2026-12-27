// Time: O(n log(S + k)), where S is the sum of all stations
// Space: O(n)
// Topic: Binary Search, Greedy, Sliding Window, Prefix Sum

import (
	"slices"
	"sort"
)

func maxPower(stations []int, r int, k int) int64 {
	n := len(stations)
	power := make([]int, n)
	window := 0
	for _, s := range stations[:r] {
		window += s
	}
	for i := range power {
		if i+r < n {
			window += stations[i+r]
		}
		if i-r > 0 {
			window -= stations[i-r-1]
		}
		power[i] = window
	}
	built := make([]int, n)
	// A city that falls short gets stations as far right as they still reach it.
	enough := func(goal int) bool {
		left, active := k, 0
		for i, p := range power {
			if i > 2*r {
				active -= built[i-2*r-1]
			}
			built[i] = max(0, goal-p-active)
			active += built[i]
			if left -= built[i]; left < 0 {
				return false
			}
		}
		return true
	}
	lowest := slices.Min(power)
	return int64(lowest + sort.Search(k, func(extra int) bool { return !enough(lowest + extra + 1) }))
}
