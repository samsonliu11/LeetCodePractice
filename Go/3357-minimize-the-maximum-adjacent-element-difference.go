// Time: O(n log V), where V is the largest value
// Space: O(n)
// Topic: Binary Search, Greedy, Array

import (
	"math"
	"sort"
)

func minDifference(nums []int) int {
	type gap struct {
		low, high int
		wide      bool
	}
	var gaps []gap
	fixed, lowest, highest := 0, math.MaxInt, 0
	last := -1
	for i := 0; i <= len(nums); i++ {
		if i < len(nums) && nums[i] < 0 {
			continue
		}
		switch {
		case last == i-1 && last >= 0 && i < len(nums):
			fixed = max(fixed, nums[i]-nums[last], nums[last]-nums[i])
		case last < i-1 && (last >= 0 || i < len(nums)):
			// A run at either end of the array has a single known neighbor.
			from, to := last, i
			if from < 0 {
				from = to
			} else if to == len(nums) {
				to = from
			}
			g := gap{min(nums[from], nums[to]), max(nums[from], nums[to]), i-last > 2}
			gaps = append(gaps, g)
			lowest, highest = min(lowest, g.low), max(highest, g.high)
		}
		last = i
	}
	if len(gaps) == 0 {
		return fixed
	}
	// One value serves the lowest neighbor and the other the highest, each as central as possible.
	possible := func(d int) bool {
		x, y := lowest+d, highest-d
		for _, g := range gaps {
			if g.high-x > d && y-g.low > d && !(g.wide && y-x <= d) {
				return false
			}
		}
		return true
	}
	return fixed + sort.Search(highest-lowest, func(extra int) bool { return possible(fixed + extra) })
}
