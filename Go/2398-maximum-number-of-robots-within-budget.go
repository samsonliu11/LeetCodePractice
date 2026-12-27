// Time: O(n)
// Space: O(n)
// Topic: Sliding Window, Monotonic Queue

func maximumRobots(chargeTimes []int, runningCosts []int, budget int64) int {
	best, sum, left := 0, 0, 0
	// The queue holds indices of decreasing charge times; the first is the window maximum.
	var queue []int
	for right, charge := range chargeTimes {
		sum += runningCosts[right]
		for len(queue) > 0 && chargeTimes[queue[len(queue)-1]] <= charge {
			queue = queue[:len(queue)-1]
		}
		queue = append(queue, right)
		for left <= right && chargeTimes[queue[0]]+(right-left+1)*sum > int(budget) {
			if queue[0] == left {
				queue = queue[1:]
			}
			sum -= runningCosts[left]
			left++
		}
		best = max(best, right-left+1)
	}
	return best
}
