// Time: O(n * m * log V), where V is the largest value
// Space: O(n + log V)
// Topic: Dynamic Programming, Monotonic Queue, Bit Manipulation

func minimumValueSum(nums []int, andValues []int) int {
	const width, inf = 17, 1 << 60
	n := len(nums)
	// previous[i] is the least sum for the first i elements with one subarray less.
	previous, current := make([]int, n+1), make([]int, n+1)
	for i := 1; i <= n; i++ {
		previous[i] = inf
	}
	queue := make([]int, 0, n)
	for _, want := range andValues {
		var zero [width]int // 1 + the last index with a zero at each bit, or 0
		queue = queue[:0]
		head, entered := 0, 0
		current[0] = inf
		for i, x := range nums {
			// The AND of nums[l..i] equals want for l in [low, high). Kept bits need l past their
			// last zero, other bits need l up to it, so both ends only move forward.
			low, high := 0, i+1
			for b := range width {
				if x>>b&1 == 0 {
					zero[b] = i + 1
				}
				if want>>b&1 == 1 {
					low = max(low, zero[b])
				} else {
					high = min(high, zero[b])
				}
			}
			for ; entered < high; entered++ {
				for len(queue) > head && previous[queue[len(queue)-1]] >= previous[entered] {
					queue = queue[:len(queue)-1]
				}
				queue = append(queue, entered)
			}
			for head < len(queue) && queue[head] < low {
				head++
			}
			current[i+1] = inf
			if head < len(queue) {
				current[i+1] = min(inf, previous[queue[head]]+x)
			}
		}
		previous, current = current, previous
	}
	if previous[n] == inf {
		return -1
	}
	return previous[n]
}
