// Time: O(n)
// Space: O(n)
// Topic: Array, Greedy, Sliding Window, Prefix Sum

import "math"

func minimumMoves(nums []int, k int, maxChanges int) int64 {
	// Ones on and next to Alice cost 0 and 1; a created one costs 2, which nothing else beats.
	close, run := 0, 0
	prefix, places := make([]int, 1, len(nums)+1), make([]int, 0, len(nums))
	for i, x := range nums {
		if x == 0 {
			run = 0
			continue
		}
		run++
		close = max(close, run)
		places = append(places, i)
		prefix = append(prefix, prefix[len(prefix)-1]+i)
	}
	close = min(close, 3, k)
	if k-close <= maxChanges {
		return int64(max(close-1, 0) + 2*(k-close))
	}
	// All changes are used; the other ones come from a window around their median.
	size := k - maxChanges
	best := math.MaxInt
	for left := 0; left+size <= len(places); left++ {
		middle, right := left+size/2, left+size
		below := places[middle]*(middle-left) - (prefix[middle] - prefix[left])
		above := prefix[right] - prefix[middle] - places[middle]*(right-middle)
		best = min(best, below+above)
	}
	return int64(best + 2*maxChanges)
}
